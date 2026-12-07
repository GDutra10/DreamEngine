#include "RuntimeAssetLoader.h"

#include <format>
#include <memory>
#include <vector>
#include <utility>


#include "../Application.h"
#include "../Audio/AudioClip.h"
#include "../Assets/Audio/AudioAssetSerializer.h"
#include "../Assets/Fonts/FontAssetSerializer.h"
#include "../Assets/Scenes/SceneAssetSerializer.h"
#include "../Assets/Shaders/ShaderAssetSerializer.h"
#include "../Assets/Textures/TextureAssetSerializer.h"
#include "../Assets/Materials/MaterialAssetSerializer.h"
#include "../Assets/Meshes/MeshAssetSerializer.h"
#include "../Assets/Prefabs/PrefabAssetSerializer.h"
#include "../Assets/UI/UiAssetSerializer.h"
#include "../GameSystem/Prefab.h"
#include "../Loggers/Logger.h"
#include "../Resources/Font.h"
#include "../Resources/TextureLoader.h"
#include "../Resources/ResourceManager.h"
#include "../Render/Material.h"
#include "../Render/Mesh.h"
#include "../Render/RenderAPI.h"
#include "../UI/UiContent.h"
#include "../UI/UiManager.h"

using namespace DreamEngine::Core;
using namespace DreamEngine::Core::Audio;
using namespace DreamEngine::Core::AssetManagement;
using namespace DreamEngine::Core::Assets::Audio;
using namespace DreamEngine::Core::Assets::Fonts;
using namespace DreamEngine::Core::Assets::Materials;
using namespace DreamEngine::Core::Assets::Meshes;
using namespace DreamEngine::Core::Assets::Prefabs;
using namespace DreamEngine::Core::Assets::Shaders;
using namespace DreamEngine::Core::Assets::Scenes;
using namespace DreamEngine::Core::Assets::Textures;
using namespace DreamEngine::Core::Assets::UI;
using namespace DreamEngine::Core::GameSystem;
using namespace DreamEngine::Core::IO::Packaging;
using namespace DreamEngine::Core::Loggers;
using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::Resources;
using namespace DreamEngine::Core::UI;

RuntimeAssetLoader::RuntimeAssetLoader(const IAssetRegistry& assetRegistry, AssetPackReader& assetPackReader, ResourceManager& resourceManager)
    : m_assetRegistry(assetRegistry), m_assetPackReader(assetPackReader), m_resourceManager(resourceManager)
{
}

bool RuntimeAssetLoader::Load(const ResourceKey& key)
{
    if (!m_assetRegistry.Contains(key))
    {
        Logger::LogWarning<RuntimeAssetLoader>(std::format("Asset not found: {}", key.resourceId));

        return false;
    }

    if (!m_loadingAssets.insert(key).second)
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Recursive asset loading detected: {}", key.resourceId));

        return false;
    }

    bool loaded = false;

    try
    {
        loaded = LoadAsset(key);
    }
    catch (...)
    {
        m_loadingAssets.erase(key);

        throw;
    }

    m_loadingAssets.erase(key);

    return loaded;
}

bool RuntimeAssetLoader::LoadAsset(const ResourceKey& key)
{
    switch (key.type)
    {
        case AssetType::Shader:
            return LoadShader(key.resourceId);

        case AssetType::Texture:
            return LoadTexture(key.resourceId);

        case AssetType::Material:
            return LoadMaterial(key.resourceId);

        case AssetType::Mesh:
            return LoadMesh(key.resourceId);

        case AssetType::Font:
            return LoadFont(key.resourceId);

        case AssetType::UI:
            return LoadUiContent(key.resourceId);

        case AssetType::Audio:
            return LoadAudio(key.resourceId);

        case AssetType::Prefab:
            return LoadPrefab(key.resourceId);

        default:
            Logger::LogWarning<RuntimeAssetLoader>(std::format("Unsupported asset type: {}", static_cast<uint32_t>(key.type)));

            return false;
    }
}

bool RuntimeAssetLoader::LoadDependencies(const std::vector<ResourceKey>& dependencies)
{
    for (const auto& dependency : dependencies)
    {
        if (!Load(dependency))
        {
            Logger::LogError<RuntimeAssetLoader>(std::format("Could not load dependency: {} (type: {})", dependency.resourceId, static_cast<uint32_t>(dependency.type)));

            return false;
        }
    }

    return true;
}

bool RuntimeAssetLoader::LoadScene(const std::string& resourceId, SceneAssetData& asset)
{
    const AssetPackEntry* entry = m_assetPackReader.Find(AssetType::Scene, resourceId);
    if (entry == nullptr)
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Scene not found: {}", resourceId));

        return false;
    }

    std::vector<uint8_t> payload;
    if (!m_assetPackReader.Read(AssetType::Scene, resourceId, payload))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not read scene: {}", resourceId));

        return false;
    }

    if (!SceneAssetSerializer::Deserialize(payload, entry->version, asset))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not deserialize scene: {}", resourceId));

        return false;
    }

    Logger::LogDebug<RuntimeAssetLoader>(std::format("Scene loaded: {}", resourceId));

    return true;
}

bool RuntimeAssetLoader::PreloadFonts()
{
    const auto fonts = m_assetRegistry.GetAssets(AssetType::Font);

    if (!LoadDependencies(fonts))
    {
        Logger::LogError<RuntimeAssetLoader>("Could not preload fonts");

        return false;
    }

    Logger::LogDebug<RuntimeAssetLoader>(std::format("Font preloading completed: {} fonts", fonts.size()));

    return true;
}

bool RuntimeAssetLoader::LoadShader(const std::string& resourceId)
{
    // Check existing resources
    if (m_resourceManager.GetShaders().contains(resourceId))
        return true;

    // Find asset metadata
    const AssetPackEntry* entry = m_assetPackReader.Find(AssetType::Shader, resourceId);

    if (entry == nullptr)
        return false;

    // Read asset payload
    std::vector<uint8_t> payload;

    if (!m_assetPackReader.Read(AssetType::Shader, resourceId, payload))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not read shader asset: {}", resourceId));

        return false;
    }

    // Deserialize asset
    ShaderAssetData asset;

    if (!ShaderAssetSerializer::Deserialize(payload, entry->version, asset))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Invalid shader asset: {}", resourceId));

        return false;
    }

    // Create resource
    RenderAPI* renderAPI = Application::Instance().GetRenderAPI();

    if (renderAPI == nullptr)
    {
        Logger::LogError<RuntimeAssetLoader>("RenderAPI is not available");

        return false;
    }

    std::unique_ptr<Shader> shader(renderAPI->CreateShader(asset.name, asset.vertexSource, asset.fragmentSource));

    if (shader == nullptr || shader->hasErrors)
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not create shader: {}", resourceId));

        return false;
    }

    // Register resource
    m_resourceManager.AddShader(resourceId, shader.get());
    shader.release();

    Logger::LogDebug<RuntimeAssetLoader>(std::format("Shader loaded: {}", resourceId));

    return true;
}

bool RuntimeAssetLoader::LoadTexture(const std::string& resourceId)
{
    // Check existing resources
    if (m_resourceManager.GetTextures().contains(resourceId))
        return true;

    // Find asset metadata
    const AssetPackEntry* entry = m_assetPackReader.Find(AssetType::Texture, resourceId);

    if (entry == nullptr)
        return false;

    // Read asset payload
    std::vector<uint8_t> payload;

    if (!m_assetPackReader.Read(AssetType::Texture, resourceId, payload))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not read texture asset: {}", resourceId));

        return false;
    }

    // Deserialize asset
    TextureAssetData asset;

    if (!TextureAssetSerializer::Deserialize(payload, entry->version, asset))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Invalid texture asset: {}", resourceId));

        return false;
    }

    // Create resource
    std::unique_ptr<Texture> texture(TextureLoader::Load(asset.data, true));

    if (texture == nullptr)
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not create texture: {}", resourceId));

        return false;
    }

    texture->name = asset.name;
    texture->type = asset.type;

    // Register resource
    m_resourceManager.AddTexture(resourceId, texture.get());
    texture.release();

    Logger::LogDebug<RuntimeAssetLoader>(std::format("Texture loaded: {}", resourceId));

    return true;
}

bool RuntimeAssetLoader::LoadMaterial(const std::string& resourceId)
{
    // Check existing resources
    if (m_resourceManager.GetMaterials().contains(resourceId))
        return true;

    // Find asset metadata
    const AssetPackEntry* entry = m_assetPackReader.Find(AssetType::Material, resourceId);
    if (entry == nullptr)
        return false;

    // Read asset payload
    std::vector<uint8_t> payload;
    if (!m_assetPackReader.Read(AssetType::Material, resourceId, payload))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not read material asset: {}", resourceId));

        return false;
    }

    // Deserialize asset
    MaterialAssetData asset;
    if (!MaterialAssetSerializer::Deserialize(payload, entry->version, asset))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Invalid material asset: {}", resourceId));

        return false;
    }

    // Resolve shader dependency
    Shader* shader = m_resourceManager.GetShader(asset.shaderId);
    if (shader == nullptr || shader->hasErrors)
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not resolve shader '{}' for material '{}'", asset.shaderId, resourceId));

        return false;
    }

    // Create resource
    auto material = std::make_unique<Material>();
    material->name = std::move(asset.name);
    material->shader = shader;
    material->ambient = asset.ambient;
    material->diffuse = asset.diffuse;
    material->specular = asset.specular;
    material->shininess = asset.shininess;

    // Register resource
    m_resourceManager.AddMaterial(resourceId, material.get());
    material.release();

    Logger::LogDebug<RuntimeAssetLoader>(std::format("Material loaded: {}", resourceId));

    return true;
}

bool RuntimeAssetLoader::LoadMesh(const std::string& resourceId)
{
    // Check existing resources
    if (m_resourceManager.GetMeshes().contains(resourceId))
        return true;

    // Find asset metadata
    const AssetPackEntry* entry = m_assetPackReader.Find(AssetType::Mesh, resourceId);
    if (entry == nullptr)
        return false;

    // Read asset payload
    std::vector<uint8_t> payload;
    if (!m_assetPackReader.Read(AssetType::Mesh, resourceId, payload))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not read mesh asset: {}", resourceId));

        return false;
    }

    // Deserialize asset
    MeshAssetData asset;
    if (!MeshAssetSerializer::Deserialize(payload, entry->version, asset))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Invalid mesh asset: {}", resourceId));

        return false;
    }

    // Resolve texture dependencies
    std::vector<Texture*> textures;
    textures.reserve(asset.textureIds.size());

    for (const auto& textureId : asset.textureIds)
    {
        Texture* texture = m_resourceManager.GetTexture(textureId);
        if (texture == nullptr)
        {
            Logger::LogError<RuntimeAssetLoader>(std::format("Could not resolve texture '{}' for mesh '{}'", textureId, resourceId));

            return false;
        }

        textures.push_back(texture);
    }

    // Create resource
    RenderAPI* renderAPI = Application::Instance().GetRenderAPI();
    if (renderAPI == nullptr)
    {
        Logger::LogError<RuntimeAssetLoader>("RenderAPI is not available");

        return false;
    }

    std::unique_ptr<Mesh> mesh(renderAPI->CreateMesh(asset.vertices, asset.indices, textures));

    if (mesh == nullptr)
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not create mesh: {}", resourceId));

        return false;
    }

    mesh->name = std::move(asset.name);
    mesh->topology = asset.topology;

    // Register resource
    m_resourceManager.AddMesh(resourceId, mesh.get());
    mesh.release();

    Logger::LogDebug<RuntimeAssetLoader>(std::format("Mesh loaded: {}", resourceId));

    return true;
}

bool RuntimeAssetLoader::LoadFont(const std::string& resourceId)
{
    // Check existing resources
    if (m_resourceManager.GetFonts().contains(resourceId))
        return true;

    // Find asset metadata
    const AssetPackEntry* entry = m_assetPackReader.Find(AssetType::Font, resourceId);
    if (entry == nullptr)
        return false;

    // Read asset payload
    std::vector<uint8_t> payload;
    if (!m_assetPackReader.Read(AssetType::Font, resourceId, payload))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not read font asset: {}", resourceId));

        return false;
    }

    // Deserialize asset
    FontAssetData asset;
    if (!FontAssetSerializer::Deserialize(payload, entry->version, asset))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Invalid font asset: {}", resourceId));

        return false;
    }

    // Create resource
    auto font = std::make_unique<Font>(std::move(asset.data));
    font->name = asset.name;

    // Register font face
    if (!UiManager::AddFont(font.get()))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not register font face: {}", resourceId));

        return false;
    }

    // Register resource
    m_resourceManager.AddFont(resourceId, font.get());
    font.release();

    Logger::LogDebug<RuntimeAssetLoader>(std::format("Font loaded: {}", resourceId));

    return true;
}

bool RuntimeAssetLoader::LoadUiContent(const std::string& resourceId)
{
    // Check existing resources
    if (m_resourceManager.GetUiContents().contains(resourceId))
        return true;

    // Find asset metadata
    const AssetPackEntry* entry = m_assetPackReader.Find(AssetType::UI, resourceId);
    if (entry == nullptr)
        return false;

    // Read asset payload
    std::vector<uint8_t> payload;
    if (!m_assetPackReader.Read(AssetType::UI, resourceId, payload))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not read UI asset: {}", resourceId));

        return false;
    }

    // Deserialize asset
    UiAssetData asset;
    if (!UiAssetSerializer::Deserialize(payload, entry->version, asset))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Invalid UI asset: {}", resourceId));

        return false;
    }

    // Create resource
    auto uiContent = std::make_unique<UiContent>();
    uiContent->name = std::move(asset.name);
    uiContent->text = std::move(asset.content);

    // Register resource
    m_resourceManager.AddUiContent(resourceId, uiContent.get());
    uiContent.release();

    Logger::LogDebug<RuntimeAssetLoader>(std::format("UI content loaded: {}", resourceId));

    return true;
}

bool RuntimeAssetLoader::LoadAudio(const std::string& resourceId)
{
    // Check existing resources
    if (m_resourceManager.GetAudios().contains(resourceId))
        return true;

    // Find asset metadata
    const AssetPackEntry* entry = m_assetPackReader.Find(AssetType::Audio, resourceId);
    if (entry == nullptr)
        return false;

    // Read asset payload
    std::vector<uint8_t> payload;
    if (!m_assetPackReader.Read(AssetType::Audio, resourceId, payload))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not read audio asset: {}", resourceId));

        return false;
    }

    // Deserialize asset
    AudioAssetData asset;
    if (!AudioAssetSerializer::Deserialize(payload, entry->version, asset))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Invalid audio asset: {}", resourceId));

        return false;
    }

    // Create resource
    auto audio = std::make_unique<AudioClip>();
    audio->name = std::move(asset.name);
    audio->data = std::move(asset.data);

    // Register resource
    m_resourceManager.AddAudio(resourceId, audio.get());
    audio.release();

    Logger::LogDebug<RuntimeAssetLoader>(std::format("Audio loaded: {}", resourceId));

    return true;
}

bool RuntimeAssetLoader::LoadPrefab(const std::string& resourceId)
{
    // Check existing resources
    if (m_resourceManager.GetPrefabs().contains(resourceId))
        return true;

    // Find asset metadata
    const AssetPackEntry* entry = m_assetPackReader.Find(AssetType::Prefab, resourceId);
    if (entry == nullptr)
        return false;

    // Read asset payload
    std::vector<uint8_t> payload;
    if (!m_assetPackReader.Read(AssetType::Prefab, resourceId, payload))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Could not read prefab asset: {}", resourceId));

        return false;
    }

    // Deserialize asset
    PrefabAssetData asset;
    if (!PrefabAssetSerializer::Deserialize(payload, entry->version, asset))
    {
        Logger::LogError<RuntimeAssetLoader>(std::format("Invalid prefab asset: {}", resourceId));

        return false;
    }

    // Create resource
    auto prefab = std::make_unique<Prefab>();
    prefab->name = std::move(asset.name);
    prefab->root = std::move(asset.root);

    // Register resource
    m_resourceManager.AddPrefab(resourceId, prefab.get());
    prefab.release();

    Logger::LogDebug<RuntimeAssetLoader>(std::format("Prefab loaded: {}", resourceId));

    return true;
}
