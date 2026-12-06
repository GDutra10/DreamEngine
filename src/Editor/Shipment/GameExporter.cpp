#include "GameExporter.h"

#include <algorithm>
#include <cctype>
#include <exception>
#include <string_view>
#include <system_error>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <chrono>

#include "Assets/Configurations/GameConfigurationAssetSerializer.h"

#include "../EditorDefine.h"

#include "../Vendors/assimp/contrib/pugixml/src/pugixml.hpp"
#include "../../Core/Loggers/Logger.h"

#include "Platform/Platform.h"
#include "GameplayCompiler.h"
#include "../Packaging/ProjectPackager.h"

using namespace DreamEngine::Editor::Shipment;
using namespace DreamEngine::Editor::Packaging;
using namespace DreamEngine::Core::Loggers;
using namespace DreamEngine::Core::Assets::Configurations;

GameExporter::GameExporter(const std::filesystem::path& distributionTemplateDirectory, const std::filesystem::path& defaultAssetsDirectory)
    : m_distributionTemplateDirectory(distributionTemplateDirectory), m_defaultAssetsDirectory(defaultAssetsDirectory)
{
}

GameExportResult GameExporter::Export(const Models::ProjectConfiguration& projectConfiguration, const Models::GameExportConfiguration& exportConfiguration) const
{
    GameExportResult result;

    const auto startTime = std::chrono::steady_clock::now();

    ExportPaths paths;
    bool ownsWorkspace = false;

    struct WorkspaceGuard
    {
        const ExportPaths& paths;
        const bool& ownsWorkspace;

        ~WorkspaceGuard() noexcept
        {
            if (ownsWorkspace)
                GameExporter::CleanupWorkspace(paths);
        }
    };

    const WorkspaceGuard workspaceGuard{paths, ownsWorkspace};

    try
    {
        // Validate export inputs.
        if (!ValidateExportConfiguration(exportConfiguration, result.errorMessage))
            return result;

        std::filesystem::path projectFile;

        if (!ValidateProjectConfiguration(projectConfiguration, projectFile, result.errorMessage))
            return result;

        if (!ValidateDistributionTemplate(result.errorMessage))
            return result;

        if (!ValidateGameplayProject(projectFile, result.errorMessage))
            return result;

        // Prepare the game configuration.
        auto gameConfiguration = exportConfiguration.gameConfiguration;

        const auto gameplayAssemblyFilename = projectFile.stem().string() + ".dll";

        gameConfiguration.scriptAssembly = (std::filesystem::path(EDITOR_SHIPMENT_MANAGED_DIRECTORY) / gameplayAssemblyFilename).generic_string();

        std::vector<uint8_t> configurationPayload;

        if (!GameConfigurationAssetSerializer::Serialize(gameConfiguration, configurationPayload))
        {
            result.errorMessage = "Invalid game configuration";

            return result;
        }

        // Resolve and validate export paths.
        paths = ResolveExportPaths(exportConfiguration);

        if (!ValidateExportPaths(projectConfiguration, paths, result.errorMessage))
            return result;

        // Prepare the temporary workspace.
        if (!PrepareWorkspace(paths, ownsWorkspace, result.errorMessage))
            return result;

        Logger::LogInfo<GameExporter>("Export workspace prepared successfully: " + paths.stagingDirectory.string());

        // Compile gameplay against the distribution framework.
        const auto frameworkPath = m_distributionTemplateDirectory / EDITOR_SHIPMENT_MANAGED_DIRECTORY / EDITOR_SHIPMENT_FRAMEWORK_FILENAME;

        const auto compilationResult = GameplayCompiler::Compile(projectFile, paths.compilationDirectory, frameworkPath);

        if (!compilationResult.isOk)
        {
            result.errorMessage = "Gameplay compilation failed: " + compilationResult.errorMessage;

            return result;
        }

        if (compilationResult.assemblyPath.filename() != std::filesystem::path(gameplayAssemblyFilename))
        {
            result.errorMessage = "Compiled gameplay assembly does not match the expected filename";

            return result;
        }

        // Assemble the distribution.
        if (!CopyDistributionTemplate(paths, result.errorMessage))
            return result;

        if (!CopyGameplayAssembly(paths, compilationResult.assemblyPath, result.errorMessage))
            return result;

        if (!RenameLauncher(paths, gameConfiguration.name, result.errorMessage))
            return result;

        // Package project assets and game configuration.
        const auto packagePath = paths.distributionDirectory / EDITOR_SHIPMENT_PACKAGE_FILENAME;

        if (std::filesystem::exists(std::filesystem::symlink_status(packagePath)))
        {
            result.errorMessage = "Distribution template unexpectedly contains an asset package";

            return result;
        }

        Logger::LogInfo<GameExporter>("Packaging game assets");

        ProjectPackager packager;

        const auto packagingResult = packager.Package(projectConfiguration, m_defaultAssetsDirectory, packagePath, &gameConfiguration);

        if (!packagingResult.success)
        {
            result.errorMessage = "Asset packaging failed: " + packagingResult.error;

            return result;
        }

        Logger::LogInfo<GameExporter>("Asset packaging completed. Total assets: " + std::to_string(packagingResult.GetTotalAssetCount()));

        // Validate the assembled distribution.
        if (!ValidateDistribution(paths, gameConfiguration, result.errorMessage))
            return result;

        Logger::LogInfo<GameExporter>("Game distribution validated successfully");

        // Mark the validated distribution as a DreamEngine export.
        if (!CreateDistributionMarker(paths.distributionDirectory, result.errorMessage))
            return result;

        // Prepare the successful result before publication.
        GameExportResult successfulResult;

        successfulResult.outputDirectory = paths.finalDirectory;

        successfulResult.executablePath = paths.finalDirectory / (gameConfiguration.name + ".exe");

        // Publish the assembled distribution.
        Logger::LogInfo<GameExporter>("Publishing game distribution: " + paths.finalDirectory.string());

        if (!PublishDistribution(paths, result.errorMessage))
            return result;

        // Publication succeeded.
        successfulResult.isOk = true;

        successfulResult.elapsedSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - startTime).count();

        return successfulResult;
    }
    catch (const std::exception& exception)
    {
        result.isOk = false;
        result.errorMessage = exception.what();
    }

    return result;
}


bool GameExporter::IsValidFile(const std::filesystem::path& filePath)
{
    return std::filesystem::is_regular_file(filePath) && std::filesystem::file_size(filePath) > 0;
}

bool GameExporter::IsValidGameName(const std::string& name)
{
    if (name.empty() || name.size() > 128)
        return false;

    if (name.front() == ' ' || name.back() == ' ')
    {
        return false;
    }

    // Restrict shipment names to ASCII letters, digits,
    // spaces, hyphens and underscores.
    for (const unsigned char character : name)
    {
        const bool isLetter = (character >= 'A' && character <= 'Z') || (character >= 'a' && character <= 'z');

        const bool isDigit = character >= '0' && character <= '9';

        if (!isLetter && !isDigit && character != ' ' && character != '-' && character != '_')
        {
            return false;
        }
    }

    std::string upperName = name;

    std::transform(upperName.begin(), upperName.end(), upperName.begin(), [](unsigned char character) { return static_cast<char>(std::toupper(character)); });

    // Windows reserved device names.
    if (upperName == "CON" || upperName == "PRN" || upperName == "AUX" || upperName == "NUL")
    {
        return false;
    }

    if (upperName.size() == 4 && (upperName.starts_with("COM") || upperName.starts_with("LPT")) && upperName[3] >= '1' && upperName[3] <= '9')
    {
        return false;
    }

    return true;
}

bool GameExporter::ValidateExportConfiguration(const Models::GameExportConfiguration& configuration, std::string& errorMessage)
{
    const auto& gameConfiguration = configuration.gameConfiguration;

    if (!IsValidGameName(gameConfiguration.name))
    {
        errorMessage = "Invalid game name: " + gameConfiguration.name;

        return false;
    }

    if (gameConfiguration.version.empty())
    {
        errorMessage = "Game version cannot be empty";

        return false;
    }

    if (gameConfiguration.startupSceneId.empty())
    {
        errorMessage = "Startup scene must be configured";

        return false;
    }

    if (configuration.outputDirectory.empty())
    {
        errorMessage = "Export output directory cannot be empty";

        return false;
    }

    if (std::filesystem::exists(configuration.outputDirectory) && !std::filesystem::is_directory(configuration.outputDirectory))
    {
        errorMessage = "Export output path is not a directory: " + configuration.outputDirectory.string();

        return false;
    }

    return true;
}

bool GameExporter::ValidateDistributionTemplate(std::string& errorMessage) const
{
    if (!std::filesystem::is_directory(m_distributionTemplateDirectory))
    {
        errorMessage = "Distribution template not found: " + m_distributionTemplateDirectory.string();

        return false;
    }

    const std::filesystem::path requiredFiles[] = {EDITOR_SHIPMENT_LAUNCHER_FILENAME,
                                                   EDITOR_SHIPMENT_CORE_FILENAME,
                                                   "glfw3.dll",

                                                   std::filesystem::path(EDITOR_SHIPMENT_MANAGED_DIRECTORY) / EDITOR_SHIPMENT_FRAMEWORK_FILENAME,

                                                   std::filesystem::path(EDITOR_SHIPMENT_RUNTIME_DIRECTORY) / "coreclr.dll",

                                                   std::filesystem::path(EDITOR_SHIPMENT_RUNTIME_DIRECTORY) / "clrjit.dll",

                                                   std::filesystem::path(EDITOR_SHIPMENT_RUNTIME_DIRECTORY) / "System.Private.CoreLib.dll"};

    for (const auto& relativePath : requiredFiles)
    {
        const auto filePath = m_distributionTemplateDirectory / relativePath;

        if (!IsValidFile(filePath))
        {
            errorMessage = "Required distribution file not found or empty: " + filePath.string();

            return false;
        }
    }

    if (!std::filesystem::is_directory(m_defaultAssetsDirectory))
    {
        errorMessage = "Default assets directory not found: " + m_defaultAssetsDirectory.string();

        return false;
    }

    return true;
}

bool GameExporter::ValidateGameplayProject(const std::filesystem::path& projectFile, std::string& errorMessage)
{
    pugi::xml_document document;

    const auto parseResult = document.load_file(projectFile.string().c_str());

    if (!parseResult)
    {
        errorMessage = "Could not read gameplay project: " + projectFile.string();

        return false;
    }

    const auto projectNode = document.child("Project");

    if (!projectNode)
    {
        errorMessage = "Invalid gameplay project: " + projectFile.string();

        return false;
    }

    std::size_t referenceCount = 0;

    for (const auto itemGroup : projectNode.children("ItemGroup"))
    {
        for (const auto reference : itemGroup.children("Reference"))
        {
            const std::string_view referenceName = reference.attribute("Include").as_string();

            if (referenceName != "DreamEngine")
                continue;

            ++referenceCount;

            if (itemGroup.attribute("Condition") || reference.attribute("Condition"))
            {
                errorMessage =
                    "Conditional DreamEngine references are not "
                    "supported for shipment";

                return false;
            }

            std::size_t hintPathCount = 0;

            for (const auto hintPath : reference.children("HintPath"))
            {
                ++hintPathCount;

                const std::string_view hintPathValue = hintPath.text().as_string();

                if (hintPath.attribute("Condition") || hintPathValue != "$(" EDITOR_DOTNET_FRAMEWORK_PATH_PROPERTY ")")
                {
                    errorMessage =
                        "Gameplay project does not support the "
                        "DreamEngine framework override. "
                        "Update the DreamEngine reference in: " +
                        projectFile.string();

                    return false;
                }
            }

            if (hintPathCount != 1)
            {
                errorMessage =
                    "Gameplay project must contain exactly one "
                    "DreamEngine HintPath";

                return false;
            }
        }
    }

    if (referenceCount != 1)
    {
        errorMessage =
            "Gameplay project must contain exactly one "
            "DreamEngine framework reference";

        return false;
    }

    return true;
}

bool GameExporter::ValidateProjectConfiguration(const Models::ProjectConfiguration& configuration, std::filesystem::path& projectFile, std::string& errorMessage)
{
    if (!configuration.isLoaded)
    {
        errorMessage = "No project is currently loaded";

        return false;
    }

    if (!std::filesystem::is_directory(configuration.projectPath))
    {
        errorMessage = "Project directory not found: " + configuration.projectPath;

        return false;
    }

    if (!std::filesystem::is_directory(configuration.csProjectPath))
    {
        errorMessage = "Gameplay project directory not found: " + configuration.csProjectPath;

        return false;
    }

    const std::filesystem::path assemblyFilename(configuration.csProjectDebugDll);

    if (assemblyFilename.empty() || assemblyFilename.has_parent_path() || assemblyFilename.has_root_path() || assemblyFilename.extension() != ".dll" ||
        assemblyFilename.stem().empty())
    {
        errorMessage = "Invalid gameplay assembly filename";

        return false;
    }

    if (Core::Platform::Platform::ArePathComponentsEqual(assemblyFilename, EDITOR_SHIPMENT_FRAMEWORK_FILENAME))
    {
        errorMessage = "Gameplay assembly filename conflicts with the DreamEngine managed framework";

        return false;
    }

    auto projectFilename = assemblyFilename;

    projectFilename.replace_extension(".csproj");

    const auto candidateProjectFile = std::filesystem::path(configuration.csProjectPath) / projectFilename;

    if (!IsValidFile(candidateProjectFile))
    {
        errorMessage = "Gameplay project file not found or empty: " + candidateProjectFile.string();

        return false;
    }

    projectFile = std::filesystem::absolute(candidateProjectFile);

    return true;
}

GameExporter::ExportPaths GameExporter::ResolveExportPaths(const Models::GameExportConfiguration& configuration)
{
    ExportPaths paths;

    const auto& gameName = configuration.gameConfiguration.name;

    paths.outputDirectory = std::filesystem::weakly_canonical(std::filesystem::absolute(configuration.outputDirectory));

    paths.finalDirectory = paths.outputDirectory / gameName;

    paths.stagingDirectory = paths.outputDirectory / (gameName + ".tmp");

    paths.compilationDirectory = paths.stagingDirectory / EDITOR_SHIPMENT_COMPILATION_DIRECTORY;

    paths.distributionDirectory = paths.stagingDirectory / EDITOR_SHIPMENT_DISTRIBUTION_DIRECTORY;

    paths.backupDirectory = paths.outputDirectory / (gameName + ".backup");

    return paths;
}

bool GameExporter::ValidateExportPaths(const Models::ProjectConfiguration& configuration, const ExportPaths& paths, std::string& errorMessage) const
{
    const auto projectDirectory = std::filesystem::weakly_canonical(configuration.projectPath);

    const auto gameplayDirectory = std::filesystem::weakly_canonical(configuration.csProjectPath);

    const auto templateDirectory = std::filesystem::weakly_canonical(m_distributionTemplateDirectory);

    const auto defaultAssetsDirectory = std::filesystem::weakly_canonical(m_defaultAssetsDirectory);

    const std::filesystem::path managedDirectories[] = {paths.finalDirectory, paths.stagingDirectory, paths.backupDirectory};

    for (const auto& directory : managedDirectories)
    {
        // Reject directories that could contain the source project.
        if (IsSameOrChildPath(directory, projectDirectory) || IsSameOrChildPath(directory, gameplayDirectory))
        {
            errorMessage = "Export directory conflicts with the source project: " + directory.string();

            return false;
        }

        // Reject overlap with project assets.
        const auto projectAssetsDirectory = projectDirectory / "Assets";

        if (IsSameOrChildPath(projectAssetsDirectory, directory) || IsSameOrChildPath(directory, projectAssetsDirectory))
        {
            errorMessage = "Export directory conflicts with project assets: " + directory.string();

            return false;
        }

        // Reject overlap with the distribution template.
        if (IsSameOrChildPath(directory, templateDirectory) || IsSameOrChildPath(templateDirectory, directory))
        {
            errorMessage = "Export directory conflicts with the distribution template: " + directory.string();

            return false;
        }

        // Reject overlap with the default engine assets.
        if (IsSameOrChildPath(directory, defaultAssetsDirectory) || IsSameOrChildPath(defaultAssetsDirectory, directory))
        {
            errorMessage = "Export directory conflicts with default engine assets: " + directory.string();

            return false;
        }
    }

    if (std::filesystem::exists(std::filesystem::symlink_status(paths.stagingDirectory)))
    {
        errorMessage = "Export staging directory already exists: " + paths.stagingDirectory.string();

        return false;
    }

    if (std::filesystem::exists(std::filesystem::symlink_status(paths.backupDirectory)))
    {
        errorMessage = "Previous export backup already exists: " + paths.backupDirectory.string();

        return false;
    }

    return ValidateDistributionOwnership(paths.finalDirectory, errorMessage);
}

bool GameExporter::PrepareWorkspace(const ExportPaths& paths, bool& ownsWorkspace, std::string& errorMessage)
{
    ownsWorkspace = false;

    std::filesystem::create_directories(paths.outputDirectory);

    if (!std::filesystem::create_directory(paths.stagingDirectory))
    {
        errorMessage = "Could not create export staging directory: " + paths.stagingDirectory.string();

        return false;
    }

    ownsWorkspace = true;

    std::filesystem::create_directory(paths.compilationDirectory);

    std::filesystem::create_directory(paths.distributionDirectory);

    return true;
}

void GameExporter::CleanupWorkspace(const ExportPaths& paths) noexcept
{
    try
    {
        std::error_code errorCode;

        std::filesystem::remove_all(paths.stagingDirectory, errorCode);

        if (errorCode)
        {
            Logger::LogWarning<GameExporter>("Could not completely remove export staging directory: " + paths.stagingDirectory.string() + ". Error: " + errorCode.message());
        }
    }
    catch (...)
    {
        // Workspace cleanup must not propagate exceptions.
    }
}

bool GameExporter::IsSameOrChildPath(const std::filesystem::path& parent, const std::filesystem::path& candidate)
{
    const auto normalizedParent = std::filesystem::weakly_canonical(std::filesystem::absolute(parent));

    const auto normalizedCandidate = std::filesystem::weakly_canonical(std::filesystem::absolute(candidate));

    auto parentIterator = normalizedParent.begin();
    auto candidateIterator = normalizedCandidate.begin();

    while (parentIterator != normalizedParent.end())
    {
        if (candidateIterator == normalizedCandidate.end())
            return false;

        if (!Core::Platform::Platform::ArePathComponentsEqual(*parentIterator, *candidateIterator))
        {
            return false;
        }

        ++parentIterator;
        ++candidateIterator;
    }

    return true;
}

bool GameExporter::CopyDistributionTemplate(const ExportPaths& paths, std::string& errorMessage) const
{
    if (!std::filesystem::is_directory(paths.distributionDirectory))
    {
        errorMessage = "Distribution directory not found: " + paths.distributionDirectory.string();

        return false;
    }

    if (!std::filesystem::is_empty(paths.distributionDirectory))
    {
        errorMessage = "Distribution directory is not empty: " + paths.distributionDirectory.string();

        return false;
    }

    for (const auto& entry : std::filesystem::recursive_directory_iterator(m_distributionTemplateDirectory))
    {
        const auto status = entry.symlink_status();

        if (!std::filesystem::is_directory(status) && !std::filesystem::is_regular_file(status))
        {
            errorMessage = "Unsupported distribution template entry: " + entry.path().string();

            return false;
        }
    }

    Logger::LogInfo<GameExporter>("Copying distribution template");

    for (const auto& entry : std::filesystem::directory_iterator(m_distributionTemplateDirectory))
    {
        const auto destination = paths.distributionDirectory / entry.path().filename();

        std::filesystem::copy(entry.path(), destination, std::filesystem::copy_options::recursive);
    }

    return true;
}

bool GameExporter::CopyGameplayAssembly(const ExportPaths& paths, const std::filesystem::path& assemblyPath, std::string& errorMessage)
{
    if (!IsValidFile(assemblyPath))
    {
        errorMessage = "Gameplay assembly not found or empty: " + assemblyPath.string();

        return false;
    }

    const auto managedDirectory = paths.distributionDirectory / EDITOR_SHIPMENT_MANAGED_DIRECTORY;

    if (!std::filesystem::is_directory(managedDirectory))
    {
        errorMessage = "Distribution managed directory not found: " + managedDirectory.string();

        return false;
    }

    const auto destination = managedDirectory / assemblyPath.filename();

    if (std::filesystem::exists(std::filesystem::symlink_status(destination)))
    {
        errorMessage = "Gameplay assembly destination already exists: " + destination.string();

        return false;
    }

    Logger::LogInfo<GameExporter>("Copying gameplay assembly: " + assemblyPath.filename().string());

    if (!std::filesystem::copy_file(assemblyPath, destination))
    {
        errorMessage = "Could not copy gameplay assembly: " + destination.string();

        return false;
    }

    return true;
}

bool GameExporter::RenameLauncher(const ExportPaths& paths, const std::string& gameName, std::string& errorMessage)
{
    const auto launcherPath = paths.distributionDirectory / EDITOR_SHIPMENT_LAUNCHER_FILENAME;

    const auto executablePath = paths.distributionDirectory / (gameName + ".exe");

    if (!IsValidFile(launcherPath))
    {
        errorMessage = "Distribution launcher not found or empty: " + launcherPath.string();

        return false;
    }

    if (launcherPath.filename() == executablePath.filename())
        return true;

    const bool isCaseOnlyRename = Core::Platform::Platform::ArePathComponentsEqual(launcherPath.filename(), executablePath.filename());

    if (!isCaseOnlyRename && std::filesystem::exists(std::filesystem::symlink_status(executablePath)))
    {
        errorMessage = "Game executable destination already exists: " + executablePath.string();

        return false;
    }

    std::filesystem::rename(launcherPath, executablePath);

    Logger::LogInfo<GameExporter>("Game executable prepared: " + executablePath.filename().string());

    return true;
}

bool GameExporter::ValidateDistribution(const ExportPaths& paths, const Core::GameSystem::GameConfiguration& gameConfiguration, std::string& errorMessage) const
{
    if (!std::filesystem::is_directory(paths.distributionDirectory))
    {
        errorMessage = "Distribution directory not found: " + paths.distributionDirectory.string();

        return false;
    }

    // Validate all files provided by the distribution template.
    for (const auto& entry : std::filesystem::recursive_directory_iterator(m_distributionTemplateDirectory))
    {
        auto relativePath = entry.path().lexically_relative(m_distributionTemplateDirectory);

        // The original launcher was renamed to the game name.
        if (relativePath == EDITOR_SHIPMENT_LAUNCHER_FILENAME)
        {
            relativePath = gameConfiguration.name + ".exe";
        }

        const auto destination = paths.distributionDirectory / relativePath;

        const auto sourceStatus = entry.symlink_status();
        const auto destinationStatus = std::filesystem::symlink_status(destination);

        if (std::filesystem::is_directory(sourceStatus))
        {
            if (!std::filesystem::is_directory(destinationStatus))
            {
                errorMessage = "Distribution directory is missing: " + destination.string();

                return false;
            }

            continue;
        }

        if (!std::filesystem::is_regular_file(sourceStatus) || !std::filesystem::is_regular_file(destinationStatus))
        {
            errorMessage = "Invalid or missing distribution file: " + destination.string();

            return false;
        }

        if (std::filesystem::file_size(entry.path()) != std::filesystem::file_size(destination))
        {
            errorMessage = "Distribution file size mismatch: " + destination.string();

            return false;
        }
    }

    // Validate the generated game artifacts.
    const std::filesystem::path generatedFiles[] = {paths.distributionDirectory / (gameConfiguration.name + ".exe"), paths.distributionDirectory / gameConfiguration.scriptAssembly,
                                                    paths.distributionDirectory / EDITOR_SHIPMENT_PACKAGE_FILENAME};

    for (const auto& filePath : generatedFiles)
    {
        if (!IsValidFile(filePath))
        {
            errorMessage = "Required game artifact is missing or empty: " + filePath.string();

            return false;
        }
    }

    return true;
}

bool GameExporter::ValidateDistributionOwnership(const std::filesystem::path& distributionDirectory, std::string& errorMessage)
{
    const auto directoryStatus = std::filesystem::symlink_status(distributionDirectory);

    // A new distribution does not require ownership validation.
    if (!std::filesystem::exists(directoryStatus))
        return true;

    if (!std::filesystem::is_directory(directoryStatus))
    {
        errorMessage = "Distribution path is not a regular directory: " + distributionDirectory.string();

        return false;
    }

    const auto markerPath = distributionDirectory / EDITOR_SHIPMENT_MARKER_FILENAME;

    const auto markerStatus = std::filesystem::symlink_status(markerPath);

    if (!std::filesystem::is_regular_file(markerStatus))
    {
        errorMessage = "Existing directory is not a recognized DreamEngine distribution: " + distributionDirectory.string();

        return false;
    }

    constexpr std::string_view expectedContent = EDITOR_SHIPMENT_MARKER_CONTENT;

    if (std::filesystem::file_size(markerPath) != expectedContent.size())
    {
        errorMessage = "Invalid DreamEngine distribution marker: " + markerPath.string();

        return false;
    }

    std::ifstream stream(markerPath, std::ios::binary);

    if (!stream.is_open())
    {
        errorMessage = "Could not read distribution marker: " + markerPath.string();

        return false;
    }

    std::string content(expectedContent.size(), '\0');

    if (!stream.read(content.data(), static_cast<std::streamsize>(content.size())))
    {
        errorMessage = "Could not read distribution marker content: " + markerPath.string();

        return false;
    }

    if (content != expectedContent)
    {
        errorMessage = "Unrecognized DreamEngine distribution marker: " + markerPath.string();

        return false;
    }

    return true;
}

bool GameExporter::CreateDistributionMarker(const std::filesystem::path& distributionDirectory, std::string& errorMessage)
{
    if (!std::filesystem::is_directory(std::filesystem::symlink_status(distributionDirectory)))
    {
        errorMessage = "Distribution directory not found or invalid: " + distributionDirectory.string();

        return false;
    }

    const auto markerPath = distributionDirectory / EDITOR_SHIPMENT_MARKER_FILENAME;

    if (std::filesystem::exists(std::filesystem::symlink_status(markerPath)))
    {
        errorMessage = "Distribution marker already exists: " + markerPath.string();

        return false;
    }

    std::ofstream stream(markerPath, std::ios::binary | std::ios::out);

    if (!stream.is_open())
    {
        errorMessage = "Could not create distribution marker: " + markerPath.string();

        return false;
    }

    constexpr std::string_view content = EDITOR_SHIPMENT_MARKER_CONTENT;

    stream.write(content.data(), static_cast<std::streamsize>(content.size()));

    stream.close();

    if (!stream)
    {
        errorMessage = "Could not write distribution marker: " + markerPath.string();

        return false;
    }

    return ValidateDistributionOwnership(distributionDirectory, errorMessage);
}

bool GameExporter::PublishDistribution(const ExportPaths& paths, std::string& errorMessage)
{
    // Validate the distribution being published.
    if (!std::filesystem::is_directory(std::filesystem::symlink_status(paths.distributionDirectory)))
    {
        errorMessage = "Distribution directory not found: " + paths.distributionDirectory.string();

        return false;
    }

    if (!ValidateDistributionOwnership(paths.distributionDirectory, errorMessage))
        return false;

    // Revalidate the destination before modifying it.
    if (!ValidateDistributionOwnership(paths.finalDirectory, errorMessage))
        return false;

    if (std::filesystem::exists(std::filesystem::symlink_status(paths.backupDirectory)))
    {
        errorMessage = "Previous export backup already exists: " + paths.backupDirectory.string();

        return false;
    }

    const bool hasPreviousDistribution = std::filesystem::exists(std::filesystem::symlink_status(paths.finalDirectory));

    std::error_code errorCode;

    // Preserve the previous distribution.
    if (hasPreviousDistribution)
    {
        std::filesystem::rename(paths.finalDirectory, paths.backupDirectory, errorCode);

        if (errorCode)
        {
            errorMessage = "Could not create distribution backup: " + paths.backupDirectory.string() + ". Error: " + errorCode.message();

            return false;
        }
    }

    // Publish the new distribution.
    std::filesystem::rename(paths.distributionDirectory, paths.finalDirectory, errorCode);

    if (errorCode)
    {
        // Restore the previous distribution if publication fails.
        std::error_code rollbackError;

        if (hasPreviousDistribution)
        {
            std::filesystem::rename(paths.backupDirectory, paths.finalDirectory, rollbackError);
        }

        errorMessage = "Could not publish game distribution: " + paths.finalDirectory.string() + ". Error: " + errorCode.message();

        if (rollbackError)
        {
            errorMessage +=
                ". Could not restore previous distribution. "
                "Previous distribution preserved at: " +
                paths.backupDirectory.string() + ". Rollback error: " + rollbackError.message();
        }

        return false;
    }

    // Publication succeeded. Backup cleanup is best-effort.
    if (hasPreviousDistribution)
    {
        try
        {
            std::error_code cleanupError;

            std::filesystem::remove_all(paths.backupDirectory, cleanupError);

            if (cleanupError)
            {
                Logger::LogWarning<GameExporter>(
                    "Game distribution published, but the previous backup "
                    "could not be completely removed: " +
                    paths.backupDirectory.string() + ". Error: " + cleanupError.message());
            }
        }
        catch (...)
        {
            // Backup cleanup must not invalidate a successful publication.
        }
    }

    return true;
}
