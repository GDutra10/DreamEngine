#include "ProjectAssetScanner.h"

#include <fstream>
#include <utility>
#include <vector>

#include "../EditorDefine.h"
#include "../Helpers/FileHelper.h"
#include "../Serializers/ModelSerializer.h"

#include "../../Core/Serializers/MaterialSerializer.h"
#include "../../Core/Serializers/AudioClipSerializer.h"
#include "../../Core/Serializers/PrefabEntityDefinitionSerializer.h"

using namespace DreamEngine::Core::Serializers;
using namespace DreamEngine::Core::GameSystem::Definitions;
using namespace DreamEngine::Core::GameSystem::Definitions::Resources;

using namespace DreamEngine::Editor::Serializers;
using namespace DreamEngine::Editor::Helpers;
using namespace DreamEngine::Editor::AssetManagement;

bool ProjectAssetScanner::Scan(const ProjectConfiguration& configuration, EditorAssetRegistry& registry)
{
    m_lastError.clear();
    m_textureSources.clear();

    EditorAssetRegistry result;

    try
    {
        const std::filesystem::path projectPath = configuration.projectPath;

        if (projectPath.empty() || !std::filesystem::is_directory(projectPath))
        {
            return Fail(projectPath, "Invalid project directory");
        }

        const std::vector<std::string> extensions = {EDITOR_DEFAULT_MATERIAL_FILE_EXTENSION, EDITOR_DEFAULT_MODEL_FILE_EXTENSION, EDITOR_DEFAULT_AUDIO_FILE_EXTENSIONS,
                                                     EDITOR_DEFAULT_PREFAB_FILE_EXTENSION,   EDITOR_DEFAULT_SCENE_FILE_EXTENSION, EDITOR_DEFAULT_UI_FILE_EXTENSION};

        const auto files = FileHelper::GetFilesWithExtensions(projectPath, extensions);

        for (const auto& file : files)
        {
            if (!ScanFile(file, configuration, result))
            {
                m_textureSources.clear();
                return false;
            }
        }
    }
    catch (const std::filesystem::filesystem_error& exception)
    {
        m_textureSources.clear();

        return Fail(configuration.projectPath, exception.what());
    }

    registry = std::move(result);

    m_textureSources.clear();

    return true;
}

bool ProjectAssetScanner::ScanFile(const std::filesystem::path& path, const ProjectConfiguration& configuration, EditorAssetRegistry& registry)
{
    const auto extension = path.extension().string();

    if (extension == EDITOR_DEFAULT_MATERIAL_FILE_EXTENSION)
        return ScanMaterial(path, registry);

    if (extension == EDITOR_DEFAULT_MODEL_FILE_EXTENSION)
        return ScanModel(path, configuration, registry);

    if (extension == EDITOR_DEFAULT_AUDIO_FILE_EXTENSIONS)
        return ScanAudio(path, registry);

    if (extension == EDITOR_DEFAULT_PREFAB_FILE_EXTENSION)
        return ScanPrefab(path, registry);

    if (extension == EDITOR_DEFAULT_SCENE_FILE_EXTENSION)
    {
        return ScanPathBasedAsset(AssetType::Scene, path, configuration, registry);
    }

    if (extension == EDITOR_DEFAULT_UI_FILE_EXTENSION)
    {
        return ScanPathBasedAsset(AssetType::UI, path, configuration, registry);
    }

    return Fail(path, "Unsupported asset extension");
}

bool ProjectAssetScanner::ScanMaterial(const std::filesystem::path& path, EditorAssetRegistry& registry)
{
    std::ifstream stream(path);

    MaterialDefinition definition;

    if (!MaterialSerializer::DeserializeDefinition(stream, definition))
    {
        return Fail(path, "Could not deserialize material definition");
    }

    return RegisterAsset({{AssetType::Material, definition.resourceId}, definition.name, path}, registry);
}

bool ProjectAssetScanner::ScanAudio(const std::filesystem::path& path, EditorAssetRegistry& registry)
{
    std::ifstream stream(path);

    AudioClipDefinition definition;

    if (!AudioClipSerializer::DeserializeDefinition(stream, definition))
    {
        return Fail(path, "Could not deserialize audio definition");
    }

    return RegisterAsset({{AssetType::Audio, definition.resourceId}, path.filename().string(), path}, registry);
}

bool ProjectAssetScanner::ScanPrefab(const std::filesystem::path& path, EditorAssetRegistry& registry)
{
    std::ifstream stream(path);

    if (!stream.is_open())
        return Fail(path, "Could not open prefab file");

    try
    {
        const auto jsonPrefab = nlohmann::json::parse(stream);

        if (!jsonPrefab.is_object())
            return Fail(path, "Invalid prefab definition");

        const auto resourceId = jsonPrefab.at("resourceId").get<std::string>();

        return RegisterAsset({{AssetType::Prefab, resourceId}, path.filename().string(), path}, registry);
    }
    catch (const nlohmann::json::exception& exception)
    {
        return Fail(path, exception.what());
    }
}

bool ProjectAssetScanner::ScanPathBasedAsset(AssetType type, const std::filesystem::path& path, const ProjectConfiguration& configuration, EditorAssetRegistry& registry)
{
    const auto relativePath = FileHelper::GetRelativePathByProject(path, configuration);

    if (relativePath.empty())
        return Fail(path, "Invalid relative asset path");

    return RegisterAsset({{type, relativePath.string()}, path.filename().string(), path}, registry);
}

bool ProjectAssetScanner::ScanModel(const std::filesystem::path& path, const ProjectConfiguration& configuration, EditorAssetRegistry& registry)
{
    std::ifstream stream(path);

    ModelMetadata metadata;

    if (!ModelSerializer::DeserializeMetadata(stream, metadata))
    {
        return Fail(path, "Could not deserialize model metadata");
    }

    for (const auto& mesh : metadata.meshes)
    {
        if (!RegisterAsset({{AssetType::Mesh, mesh.resourceId}, mesh.name, path}, registry))
        {
            return false;
        }
    }

    for (const auto& texture : metadata.textures)
    {
        if (!RegisterTexture(texture, path, configuration, registry))
        {
            return false;
        }
    }

    return true;
}

bool ProjectAssetScanner::RegisterTexture(const TextureDefinition& definition, const std::filesystem::path& modelPath, const ProjectConfiguration& configuration,
                                          EditorAssetRegistry& registry)
{
    std::filesystem::path texturePath = definition.path;

    if (texturePath.is_relative())
    {
        texturePath = std::filesystem::path(configuration.projectPath) / texturePath;
    }

    texturePath = std::filesystem::weakly_canonical(texturePath);

    const auto existing = m_textureSources.find(definition.resourceId);

    if (existing != m_textureSources.end())
    {
        const auto& source = existing->second;

        if (source.resolvedPath != texturePath || source.definition.type != definition.type || source.definition.name != definition.name)
        {
            return Fail(modelPath, "Conflicting texture resource ID: " + definition.resourceId);
        }

        // Same resource referenced by another mesh.
        return true;
    }

    if (!RegisterAsset({{AssetType::Texture, definition.resourceId}, definition.name, modelPath}, registry))
    {
        return false;
    }

    m_textureSources.emplace(definition.resourceId, TextureSource{definition, texturePath});

    return true;
}

bool ProjectAssetScanner::RegisterAsset(const EditorAssetRegistryEntry& entry, EditorAssetRegistry& registry)
{
    if (registry.Contains(entry.key))
    {
        return Fail(entry.sourcePath, "Duplicate resource ID: " + entry.key.resourceId);
    }

    if (!registry.Register(entry))
    {
        return Fail(entry.sourcePath, "Could not register resource: " + entry.key.resourceId);
    }

    return true;
}

bool ProjectAssetScanner::Fail(const std::filesystem::path& path, const std::string& message)
{
    m_lastError = path.string() + ": " + message;

    return false;
}

const std::string& ProjectAssetScanner::GetLastError() const noexcept
{
    return m_lastError;
}