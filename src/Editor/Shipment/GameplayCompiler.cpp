#include "GameplayCompiler.h"

#include <exception>

#include "../Controllers/DotNetCliController.h"
#include "../EditorDefine.h"

#include "Loggers/Logger.h"

namespace DreamEngine::Editor::Shipment
{

using namespace DreamEngine::Editor::Controllers;
using namespace DreamEngine::Core::Loggers;

GameplayCompilationResult GameplayCompiler::Compile(const std::filesystem::path& projectFile, const std::filesystem::path& stagingDirectory,
                                                    const std::filesystem::path& frameworkPath)
{
    GameplayCompilationResult result;

    try
    {
        if (!std::filesystem::is_regular_file(projectFile))
        {
            result.errorMessage = "Gameplay project file does not exist: " + projectFile.string();

            return result;
        }

        if (projectFile.extension() != ".csproj")
        {
            result.errorMessage = "Invalid gameplay project file: " + projectFile.string();

            return result;
        }

        if (stagingDirectory.empty())
        {
            result.errorMessage = "Gameplay staging directory cannot be empty!";

            return result;
        }

        if (!std::filesystem::is_regular_file(frameworkPath))
        {
            result.errorMessage = "DreamEngine managed framework not found: " + frameworkPath.string();

            return result;
        }

        if (frameworkPath.filename() != "DreamEngine.dll")
        {
            result.errorMessage = "Invalid DreamEngine managed framework: " + frameworkPath.string();

            return result;
        }

        if (std::filesystem::file_size(frameworkPath) == 0)
        {
            result.errorMessage = "DreamEngine managed framework is empty: " + frameworkPath.string();

            return result;
        }

        const auto absoluteProjectFile = std::filesystem::absolute(projectFile);

        const auto absoluteStagingDirectory = std::filesystem::absolute(stagingDirectory);

        const auto absoluteFrameworkPath = std::filesystem::absolute(frameworkPath);

        // Require a fresh or empty staging directory.
        if (std::filesystem::exists(absoluteStagingDirectory))
        {
            if (!std::filesystem::is_directory(absoluteStagingDirectory) || !std::filesystem::is_empty(absoluteStagingDirectory))
            {
                result.errorMessage = "Gameplay staging directory must be empty: " + absoluteStagingDirectory.string();

                return result;
            }
        }
        else
        {
            std::filesystem::create_directories(absoluteStagingDirectory);
        }

        Logger::LogInfo<GameplayCompiler>("Compiling gameplay assembly: " + absoluteProjectFile.string());

        Logger::LogInfo<GameplayCompiler>("Using managed framework: " + absoluteFrameworkPath.string());

        const int buildResult = DotNetCliController::BuildForShipment(absoluteProjectFile, absoluteStagingDirectory, absoluteFrameworkPath);

        if (buildResult != EDITOR_DOTNET_CLI_COMMAND_RESULT_SUCCESS)
        {
            result.errorMessage = "Gameplay compilation failed with error code: " + std::to_string(buildResult);

            return result;
        }

        const auto assemblyPath = absoluteStagingDirectory / (absoluteProjectFile.stem().string() + ".dll");

        if (!std::filesystem::is_regular_file(assemblyPath))
        {
            result.errorMessage = "Gameplay assembly was not generated: " + assemblyPath.string();

            return result;
        }

        if (std::filesystem::file_size(assemblyPath) == 0)
        {
            result.errorMessage = "Generated gameplay assembly is empty: " + assemblyPath.string();

            return result;
        }

        result.assemblyPath = assemblyPath;
        result.isOk = true;

        Logger::LogInfo<GameplayCompiler>("Gameplay assembly compiled successfully: " + assemblyPath.string());
    }
    catch (const std::exception& exception)
    {
        result.isOk = false;
        result.assemblyPath.clear();
        result.errorMessage = exception.what();
    }

    return result;
}

}  // namespace DreamEngine::Editor::Shipment