#include "ProjectController.h"

#include <fstream>
#include <format>
#include <exception>

#include "Application.h"
#include "DotNetCliController.h"
#include "EngineDefine.h"
#include "Loggers/Logger.h"
#include "GameSystem/GameConfiguration.h"

#include "../EditorDefine.h"
#include "../Helpers/FileHelper.h"
#include "../Serializers/ProjectConfigurationSerializer.h"
#include "../Packaging/ProjectPackager.h"
#include "../Helpers/FileHelper.h"
#include "../Shipment/GameExporter.h"

#include "../Vendors/assimp/contrib/pugixml/src/pugixml.hpp"
#include "IO/File.h"
#include "Render/Factories/MeshFactory.h"
#include "Resources/ResourceManager.h"
#include "Platform/Platform.h"

#include "../Vendors/stb_image.h"

using namespace DreamEngine::Core::Loggers;
using namespace DreamEngine::Editor::Controllers;
using namespace DreamEngine::Editor::Helpers;
using namespace DreamEngine::Editor::Serializers;
using namespace DreamEngine::Editor::Packaging;
using namespace DreamEngine::Editor::Helpers;
using namespace DreamEngine::Editor::Shipment;

ProjectController::ProjectController(EditorContext& editorContext, ResourceController& resourceController, ScriptController& scriptController) 
    : m_editorContext(editorContext)
    , m_resourceController(resourceController)
    , m_scriptController(scriptController) {}

ResultWithData<ProjectConfiguration> ProjectController::CreateProjectConfiguration(std::filesystem::path selectedPah, std::string projectName)
{
    ResultWithData<ProjectConfiguration> result = { };
    ProjectConfiguration projectConfiguration;
    std::string projectPath = selectedPah.string() + "\\" + projectName;

    if (!std::filesystem::create_directories(projectPath))
    {
        result.isOk = false;
        result.errorMessage = "Could not create project directory";

        return result;
    }

    std::filesystem::create_directories(projectPath + "\\Assets");
    std::filesystem::create_directories(projectPath + "\\Assets\\Materials");
    std::filesystem::create_directories(projectPath + "\\Assets\\Models");
    std::filesystem::create_directories(projectPath + "\\Assets\\Scenes");
    std::filesystem::create_directories(projectPath + "\\Assets\\UIs");
    std::filesystem::create_directories(projectPath + "\\Assets\\Textures");

    const int newSolutionResult = DotNetCliController::NewSolution(projectPath, projectName);

    if (newSolutionResult != EDITOR_DOTNET_CLI_COMMAND_RESULT_SUCCESS)
    {
        result.isOk = false;
        result.errorMessage = "Could not create the solution";

        return result;
    }

    const int newClassLibResult = DotNetCliController::NewClassLib(projectPath, projectName);

    if (newClassLibResult != EDITOR_DOTNET_CLI_COMMAND_RESULT_SUCCESS)
    {
        result.isOk = false;
        result.errorMessage = "Could not create CS project";

        return result;
    }
    else
    {
        // remove default class created by dotnet cli
        std::filesystem::remove(projectPath + "\\Class1.cs");

        if (!TryAddDreamEngineReferenceInCsproj(projectPath, projectName))
        {
            result.isOk = false;
            result.errorMessage = "Could not add DreamEngine reference in csproj";
            return result;
        }
    }

    const int addProjectToSolutionResult = DotNetCliController::AddProjectToSolution(projectPath, projectName, projectName);

    if (addProjectToSolutionResult != EDITOR_DOTNET_CLI_COMMAND_RESULT_SUCCESS)
    {
        result.isOk = false;
        result.errorMessage = "Could not add project in solution";

        return result;
    }

    projectConfiguration.projectName = projectName + EDITOR_PROJECT_FILE_EXTENSION;
    projectConfiguration.projectPath = projectPath;
    projectConfiguration.csSolution = projectName + ".sln";
    projectConfiguration.csProjectPath = projectConfiguration.projectPath;
    projectConfiguration.csProjectDebugDll = projectName + ".dll";
    projectConfiguration.csProjectDebugPath = (std::filesystem::path(projectPath) / "bin" / "Debug" / EDITOR_DOTNET_TARGET_FRAMEWORK).string();

    std::ofstream file(projectConfiguration.projectPath + "\\" + projectConfiguration.projectName);

    if (file.is_open())
    {
        file << ProjectConfigurationSerializer::Serialize(projectConfiguration);
        file.close();

        result.data = projectConfiguration;
        result.isOk = true;

        Core::Loggers::Logger::LogTrace<ProjectController>("Created project successfully");
    }
    else
    {
        Core::Loggers::Logger::LogError<ProjectController>("Failed to open the file");
        result.errorMessage = "Failed to open the file";
        result.isOk = false;
    }

    return result;
}

void ProjectController::LoadProjectConfiguration()
{
    ProjectConfiguration& projectConfiguration = m_editorContext.GetProjectConfiguration();

    if (projectConfiguration.isLoaded && !projectConfiguration.projectName.empty())
        LoadProjectConfiguration(projectConfiguration);
    else
        Loggers::Logger::LogWarning<ProjectController>("There is no project loaded");
}

void ProjectController::LoadProjectConfiguration(ProjectConfiguration& projectConfiguration)
{
    Loggers::Logger::LogTrace<ProjectController>("Loading project configuration -> Start");

    // reset entities
    m_editorContext.GetEntityManager()->Reset();

    // Unload all resources from previous project
    m_resourceController.UnloadAllResources();

    projectConfiguration.isLoaded = true;
    m_editorContext.SetProjectConfiguration(projectConfiguration);

    // Load Resources
    LoadDefaultResources();
    LoadResourcesFromProject(projectConfiguration);

    Loggers::Logger::LogTrace<ProjectController>("Loading project configuration -> Finish");
}

void ProjectController::GenerateAssetPackage()
{
    const auto& projectConfiguration = m_editorContext.GetProjectConfiguration();

    if (!projectConfiguration.isLoaded)
    {
        Logger::LogError<ProjectController>("No project is currently loaded");

        return;
    }

    try
    {
        const auto executableDirectory = Core::Platform::Platform::GetExecutableDirectory();

        const auto defaultAssetsPath = executableDirectory / EDITOR_DEFAULT_ASSETS_DIRECTORY;

        const auto outputPath = std::filesystem::path(projectConfiguration.projectPath) / "Build" / EDITOR_SHIPMENT_PACKAGE_FILENAME;

        ProjectPackager packager;

        packager.Package(projectConfiguration, defaultAssetsPath, outputPath, nullptr);
    }
    catch (const std::exception& exception)
    {
        Logger::LogError<ProjectController>("Could not generate asset package: " + std::string(exception.what()));
    }
}

GameExportResult ProjectController::ExportGame(const GameExportConfiguration& configuration)
{
    try
    {
        const auto& projectConfiguration = m_editorContext.GetProjectConfiguration();

        const auto executableDirectory = Core::Platform::Platform::GetExecutableDirectory();

        const auto distributionTemplateDirectory = executableDirectory / EDITOR_SHIPMENT_TEMPLATES_DIRECTORY / EDITOR_SHIPMENT_WINDOWS_X64_TEMPLATE;

        const auto defaultAssetsDirectory = executableDirectory / EDITOR_DEFAULT_ASSETS_DIRECTORY;

        const GameExporter exporter(distributionTemplateDirectory, defaultAssetsDirectory);

        return exporter.Export(projectConfiguration, configuration);
    }
    catch (const std::exception& exception)
    {
        GameExportResult result;

        result.errorMessage = exception.what();

        return result;
    }
}

void ProjectController::LoadDefaultResources()
{
    // add default shader
    const std::string vertexShader = Core::IO::File::ReadAllText("Assets/Shaders/default.vert.glsl");
    const std::string fragmentShader = Core::IO::File::ReadAllText("Assets/Shaders/default.frag.glsl");
    Shader* shader = Core::Application::Instance().GetRenderAPI()->CreateShader(DEFAULT_SHADER_NAME, vertexShader, fragmentShader);
    shader->name = DEFAULT_SHADER_NAME;
    ResourceManager::Instance().AddShader(shader->name, shader);

    // add outline shader
    const std::string outlineVertexShader = Core::IO::File::ReadAllText("Assets/Shaders/outline.vert.glsl");
    const std::string outlineFragmentShader = Core::IO::File::ReadAllText("Assets/Shaders/outline.frag.glsl");
    Shader* outlineShader = Core::Application::Instance().GetRenderAPI()->CreateShader(EDITOR_OUTLINE_SHADER_NAME, outlineVertexShader, outlineFragmentShader);
    outlineShader->name = EDITOR_OUTLINE_SHADER_NAME;
    ResourceManager::Instance().AddShader(outlineShader->name, outlineShader);

    // add default material
    Material* material = new Material();
    material->name = DEFAULT_MATERIAL_NAME;
    material->shader = shader;
    material->specular = {0.5f, 0.5f, 0.5f};
    material->ambient = {0.2f, 0.2f, 0.2f};
    material->diffuse = {0.8f, 0.8f, 0.8f};
    material->shininess = 32.0f;
    ResourceManager::Instance().AddMaterial(DEFAULT_MATERIAL_NAME, material);

    // add default texture
    int width, height, nrChannels;
    unsigned char* data = stbi_load("Assets/Textures/defaulttexture.jpg", &width, &height, &nrChannels, 0);
    Texture* texture = Core::Application::Instance().GetRenderAPI()->CreateTexture(data, width, height, nrChannels);
    texture->name = DEFAULT_TEXTURE_NAME;
    stbi_image_free(data);

    if (texture != nullptr)
    {
        texture->type = Diffuse;
        ResourceManager::Instance().AddTexture(DEFAULT_TEXTURE_NAME, texture);
    }

    Mesh* cubeMesh = Factories::MeshFactory::CreateMesh(Cube);
    cubeMesh->name = DEFAULT_CUBE_MESH_NAME;
    ResourceManager::Instance().AddMesh(DEFAULT_CUBE_MESH_NAME, cubeMesh);

    Mesh* sphereMesh = Factories::MeshFactory::CreateMesh(Sphere);
    sphereMesh->name = DEFAULT_SPHERE_MESH_NAME;
    ResourceManager::Instance().AddMesh(DEFAULT_SPHERE_MESH_NAME, sphereMesh);

    Mesh* capsuleMesh = Factories::MeshFactory::CreateMesh(Capsule);
    capsuleMesh->name = DEFAULT_CAPSULE_MESH_NAME;
    ResourceManager::Instance().AddMesh(DEFAULT_CAPSULE_MESH_NAME, capsuleMesh);

    Mesh* cylinderMesh = Factories::MeshFactory::CreateMesh(Cylinder);
    cylinderMesh->name = DEFAULT_CYLINDER_MESH_NAME;
    ResourceManager::Instance().AddMesh(DEFAULT_CYLINDER_MESH_NAME, cylinderMesh);

    Mesh* planeMesh = Factories::MeshFactory::CreateMesh(Plane);
    planeMesh->name = DEFAULT_PLANE_MESH_NAME;
    ResourceManager::Instance().AddMesh(DEFAULT_PLANE_MESH_NAME, planeMesh);
}

void ProjectController::LoadResourcesFromProject(const ProjectConfiguration& projectConfiguration)
{
    // TODO: load all resources from the project

    m_scriptController.ReloadScripts();

    std::vector<std::string> materialFiles = Helpers::FileHelper::GetFilesWithExtension(projectConfiguration.projectPath, EDITOR_DEFAULT_MATERIAL_FILE_EXTENSION);
    m_resourceController.LoadMaterials(materialFiles);

    std::vector<std::string> modelFiles = Helpers::FileHelper::GetFilesWithExtension(projectConfiguration.projectPath, EDITOR_DEFAULT_MODEL_FILE_EXTENSION);
    m_resourceController.LoadModels(modelFiles);

    std::vector<std::string> uiFiles = Helpers::FileHelper::GetFilesWithExtension(projectConfiguration.projectPath, EDITOR_DEFAULT_UI_FILE_EXTENSION);
    m_resourceController.LoadUiContents(uiFiles);

    std::vector<std::string> prefabFiles = Helpers::FileHelper::GetFilesWithExtension(projectConfiguration.projectPath, EDITOR_DEFAULT_PREFAB_FILE_EXTENSION);
    m_resourceController.LoadPrefabs(prefabFiles);
    
    std::vector<std::string> audioFiles = Helpers::FileHelper::GetFilesWithExtension(projectConfiguration.projectPath, EDITOR_DEFAULT_AUDIO_FILE_EXTENSIONS);
    m_resourceController.LoadAudios(audioFiles);
}

bool ProjectController::TryAddDreamEngineReferenceInCsproj(const std::string& projectPath, const std::string& projectName)
{
    const auto csprojPath = std::filesystem::path(projectPath) / (projectName + ".csproj");
    const auto executableDirectory = Core::Platform::Platform::GetExecutableDirectory();
    const auto frameworkPath = executableDirectory / "Managed" / "DreamEngine.dll";

    if (!std::filesystem::is_regular_file(frameworkPath))
    {
        Logger::LogError<ProjectController>("DreamEngine managed framework not found: " + frameworkPath.string());

        return false;
    }

    pugi::xml_document doc;
    const auto result = doc.load_file(csprojPath.string().c_str());

    if (!result)
    {
        Logger::LogError<ProjectController>("Could not load C# project: " + csprojPath.string());

        return false;
    }

    auto projectNode = doc.child("Project");

    if (!projectNode)
    {
        Logger::LogError<ProjectController>("Invalid C# project: " + csprojPath.string());

        return false;
    }

    // Configure the default managed framework path.
    pugi::xml_node frameworkProperty;

    for (auto propertyGroup : projectNode.children("PropertyGroup"))
    {
        if (propertyGroup.attribute("Condition"))
            continue;

        frameworkProperty = propertyGroup.child(EDITOR_DOTNET_FRAMEWORK_PATH_PROPERTY);

        if (frameworkProperty)
            break;
    }

    if (!frameworkProperty)
    {
        auto propertyGroup = projectNode.prepend_child("PropertyGroup");
        frameworkProperty = propertyGroup.append_child(EDITOR_DOTNET_FRAMEWORK_PATH_PROPERTY);
    }

    auto condition = frameworkProperty.attribute("Condition");

    if (!condition)
        condition = frameworkProperty.append_attribute("Condition");

    condition = "'$(" EDITOR_DOTNET_FRAMEWORK_PATH_PROPERTY ")' == ''";
    frameworkProperty.text().set(frameworkPath.string().c_str());

    // Find the existing DreamEngine reference.
    pugi::xml_node reference;

    for (auto itemGroup : projectNode.children("ItemGroup"))
    {
        for (auto existingReference : itemGroup.children("Reference"))
        {
            const std::string referenceName = existingReference.attribute("Include").as_string();

            if (referenceName == "DreamEngine")
            {
                reference = existingReference;
                break;
            }
        }

        if (reference)
            break;
    }

    if (!reference)
    {
        auto itemGroup = projectNode.append_child("ItemGroup");

        reference = itemGroup.append_child("Reference");
        reference.append_attribute("Include") = "DreamEngine";
    }

    // Replace existing HintPath entries.
    while (reference.remove_child("HintPath"))
    {
    }

    auto hintPath = reference.append_child("HintPath");

    hintPath.text().set("$(" EDITOR_DOTNET_FRAMEWORK_PATH_PROPERTY ")");

    if (!doc.save_file(csprojPath.string().c_str()))
    {
        Logger::LogError<ProjectController>("Could not save C# project: " + csprojPath.string());

        return false;
    }

    Logger::LogInfo<ProjectController>("DreamEngine framework reference configured successfully");

    return true;
}
