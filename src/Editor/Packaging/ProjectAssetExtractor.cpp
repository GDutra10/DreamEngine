#include "ProjectAssetExtractor.h"

#include <fstream>
#include <utility>

#include "../EditorDefine.h"

#include "../Helpers/FileHelper.h"
#include "../Serializers/ModelSerializer.h"


#include "../../Core/EngineDefine.h"
#include "../../Core/Serializers/MaterialSerializer.h"
#include "../../Core/Serializers/AudioClipSerializer.h"
#include "../../Core/Serializers/PrefabEntityDefinitionSerializer.h"
#include "../../Core/Serializers/SceneDefinitionSerializer.h"

#include "../../Core/Assets/Materials/MaterialAssetSerializer.h"
#include "../../Core/Assets/Audio/AudioAssetSerializer.h"
#include "../../Core/Assets/Meshes/MeshAssetSerializer.h"
#include "../../Core/Assets/Textures/TextureAssetSerializer.h"
#include "../../Core/Assets/UI/UiAssetSerializer.h"
#include "../../Core/Assets/Prefabs/PrefabAssetSerializer.h"
#include "../../Core/Assets/Scenes/SceneAssetSerializer.h"

using namespace DreamEngine::Editor::Packaging;
using namespace DreamEngine::Editor::Helpers;
using namespace DreamEngine::Editor::Serializers;
using namespace DreamEngine::Editor::AssetManagement::Definitions;

using namespace DreamEngine::Core::Serializers;
using namespace DreamEngine::Core::GameSystem::Definitions;
using namespace DreamEngine::Core::GameSystem::Definitions::Resources;

using namespace DreamEngine::Core::Assets::Materials;
using namespace DreamEngine::Core::Assets::Audio;
using namespace DreamEngine::Core::Assets::Meshes;
using namespace DreamEngine::Core::Assets::Textures;
using namespace DreamEngine::Core::Assets::UI;
using namespace DreamEngine::Core::Assets::Prefabs;
using namespace DreamEngine::Core::Assets::Scenes;

bool ProjectAssetExtractor::Extract(const EditorAssetRegistryEntry& entry, const ProjectConfiguration& configuration, PackagedAsset& asset)
{
    m_lastError.clear();

    PackagedAsset result;
    result.key = entry.key;

    bool success = false;

    try
    {
        switch (entry.key.type)
        {
            case AssetType::Material:
                success = ExtractMaterial(entry, result);
                break;

            case AssetType::Audio:
                success = ExtractAudio(entry, configuration, result);
                break;

            case AssetType::Mesh:
                success = ExtractMesh(entry, result);
                break;

            case AssetType::Texture:
                success = ExtractTexture(entry, configuration, result);
                break;

            case AssetType::UI:
                success = ExtractUI(entry, result);
                break;

            case AssetType::Prefab:
                success = ExtractPrefab(entry, result);
                break;

            case AssetType::Scene:
                success = ExtractScene(entry, result);
                break;

            default:
                return Fail(entry, "Unsupported project asset type");
        }
    }
    catch (const std::filesystem::filesystem_error& exception)
    {
        return Fail(entry, exception.what());
    }
    catch (const nlohmann::json::exception& exception)
    {
        return Fail(entry, exception.what());
    }

    if (!success)
        return false;

    asset = std::move(result);

    return true;
}

bool ProjectAssetExtractor::ExtractMaterial(const EditorAssetRegistryEntry& entry, PackagedAsset& asset)
{
    std::ifstream stream(entry.sourcePath);

    MaterialDefinition definition;

    if (!MaterialSerializer::DeserializeDefinition(stream, definition))
    {
        return Fail(entry, "Could not deserialize material definition");
    }

    if (definition.resourceId != entry.key.resourceId)
    {
        return Fail(entry, "Material resource ID mismatch");
    }

    MaterialAssetData data;

    data.name = definition.name;
    data.shaderId = definition.shaderId;

    data.ambient = definition.ambient;
    data.diffuse = definition.diffuse;
    data.specular = definition.specular;
    data.shininess = definition.shininess;

    asset.version = DEPK_MATERIAL_ASSET_VERSION;

    if (!MaterialAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail(entry, "Could not serialize material asset");
    }

    asset.dependencies.push_back({AssetType::Shader, data.shaderId});

    return true;
}

bool ProjectAssetExtractor::ExtractAudio(const EditorAssetRegistryEntry& entry, const ProjectConfiguration& configuration, PackagedAsset& asset)
{
    std::ifstream stream(entry.sourcePath);

    AudioClipDefinition definition;

    if (!AudioClipSerializer::DeserializeDefinition(stream, definition))
    {
        return Fail(entry, "Could not deserialize audio definition");
    }

    if (definition.resourceId != entry.key.resourceId)
    {
        return Fail(entry, "Audio resource ID mismatch");
    }

    const auto audioPath = ResolveSourcePath(definition.filePath, configuration);

    AudioAssetData data;

    data.name = entry.name;

    if (!FileHelper::ReadBinaryFile(audioPath, data.data))
    {
        return Fail(entry, "Could not read audio file: " + audioPath.string());
    }

    asset.version = DEPK_AUDIO_ASSET_VERSION;

    if (!AudioAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail(entry, "Could not serialize audio asset");
    }

    return true;
}

bool ProjectAssetExtractor::ExtractMesh(const EditorAssetRegistryEntry& entry, PackagedAsset& asset)
{
    std::ifstream stream(entry.sourcePath);

    ModelDefinition definition;

    if (!ModelSerializer::DeserializeDefinition(stream, definition))
    {
        return Fail(entry, "Could not deserialize model definition");
    }

    for (auto& mesh : definition.meshes)
    {
        if (mesh.resourceId != entry.key.resourceId)
            continue;

        MeshAssetData data;

        data.name = mesh.name;
        data.topology = mesh.topology;

        data.vertices = std::move(mesh.vertices);
        data.indices = std::move(mesh.indices);

        data.textureIds.reserve(mesh.textures.size());
        asset.dependencies.reserve(mesh.textures.size());

        for (const auto& texture : mesh.textures)
        {
            data.textureIds.push_back(texture.resourceId);

            asset.dependencies.push_back({AssetType::Texture, texture.resourceId});
        }

        asset.version = DEPK_MESH_ASSET_VERSION;

        if (!MeshAssetSerializer::Serialize(data, asset.payload))
        {
            return Fail(entry, "Could not serialize mesh asset");
        }

        return true;
    }

    return Fail(entry, "Mesh resource ID not found in model");
}

bool ProjectAssetExtractor::ExtractTexture(const EditorAssetRegistryEntry& entry, const ProjectConfiguration& configuration, PackagedAsset& asset)
{
    std::ifstream stream(entry.sourcePath);

    ModelMetadata metadata;

    if (!ModelSerializer::DeserializeMetadata(stream, metadata))
    {
        return Fail(entry, "Could not deserialize model metadata");
    }

    for (const auto& texture : metadata.textures)
    {
        if (texture.resourceId != entry.key.resourceId)
            continue;

        const auto texturePath = ResolveSourcePath(texture.path, configuration);

        TextureAssetData data;

        data.name = texture.name;
        data.type = texture.type;

        if (!FileHelper::ReadBinaryFile(texturePath, data.data))
        {
            return Fail(entry, "Could not read texture file: " + texturePath.string());
        }

        asset.version = DEPK_TEXTURE_ASSET_VERSION;

        if (!TextureAssetSerializer::Serialize(data, asset.payload))
        {
            return Fail(entry, "Could not serialize texture asset");
        }

        return true;
    }

    return Fail(entry, "Texture resource ID not found in model");
}

bool ProjectAssetExtractor::ExtractUI(const EditorAssetRegistryEntry& entry, PackagedAsset& asset)
{
    UiAssetData data;

    data.name = entry.name;

    if (!FileHelper::ReadTextFile(entry.sourcePath, data.content))
    {
        return Fail(entry, "Could not read UI source file");
    }

    asset.version = DEPK_UI_ASSET_VERSION;

    if (!UiAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail(entry, "Could not serialize UI asset");
    }

    return true;
}

std::filesystem::path ProjectAssetExtractor::ResolveSourcePath(const std::filesystem::path& path, const ProjectConfiguration& configuration)
{
    if (path.is_absolute())
        return path.lexically_normal();

    return (std::filesystem::path(configuration.projectPath) / path).lexically_normal();
}

bool ProjectAssetExtractor::Fail(const EditorAssetRegistryEntry& entry, const std::string& message)
{
    m_lastError = entry.sourcePath.string() + " [" + entry.key.resourceId + "]: " + message;

    return false;
}

const std::string& ProjectAssetExtractor::GetLastError() const noexcept
{
    return m_lastError;
}

bool ProjectAssetExtractor::ExtractPrefab(const EditorAssetRegistryEntry& entry, PackagedAsset& asset)
{
    std::ifstream stream(entry.sourcePath);

    if (!stream.is_open())
        return Fail(entry, "Could not open prefab file");

    const auto jsonDefinition = nlohmann::json::parse(stream);

    PrefabAssetData data;

    data.name = entry.name;

    data.root = PrefabEntityDefinitionSerializer::Deserialize(jsonDefinition);

    if (data.root.resourceId != entry.key.resourceId)
    {
        return Fail(entry, "Prefab resource ID mismatch");
    }

    asset.version = DEPK_PREFAB_ASSET_VERSION;

    if (!PrefabAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail(entry, "Could not serialize prefab asset");
    }

    EntityDependencyCollector::Collect(data.root, asset.dependencies);

    return true;
}

bool ProjectAssetExtractor::ExtractScene(const EditorAssetRegistryEntry& entry, PackagedAsset& asset)
{
    std::ifstream stream(entry.sourcePath);

    if (!stream.is_open())
        return Fail(entry, "Could not open scene file");

    const auto jsonDefinition = nlohmann::json::parse(stream);

    SceneAssetData data;

    data.name = entry.name;

    data.definition = SceneDefinitionSerializer::Deserialize(jsonDefinition);

    asset.version = DEPK_SCENE_ASSET_VERSION;

    if (!SceneAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail(entry, "Could not serialize scene asset");
    }

    EntityDependencyCollector::Collect(data.definition, asset.dependencies);

    return true;
}