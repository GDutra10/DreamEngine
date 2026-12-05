#include "DefaultAssetCollector.h"

#include <fstream>
#include <iterator>
#include <utility>
#include <cmath>
#include <format>

#include "../EditorDefine.h"
#include "../Helpers/FileHelper.h"

#include "../../Core/EngineDefine.h"

#include "../../Core/Assets/Shaders/ShaderAssetSerializer.h"
#include "../../Core/Assets/Materials/MaterialAssetSerializer.h"
#include "../../Core/Assets/Textures/TextureAssetSerializer.h"
#include "../../Core/Assets/Fonts/FontAssetSerializer.h"
#include "../../Core/Assets/Meshes/MeshAssetSerializer.h"

using namespace DreamEngine::Editor::Helpers;
using namespace DreamEngine::Editor::Packaging;

using namespace DreamEngine::Core::Assets::Shaders;
using namespace DreamEngine::Core::Assets::Materials;
using namespace DreamEngine::Core::Assets::Textures;
using namespace DreamEngine::Core::Assets::Fonts;
using namespace DreamEngine::Core::Assets::Meshes;
using namespace DreamEngine::Core::Render::Factories;

bool DefaultAssetCollector::Collect(const std::filesystem::path& assetsPath, std::vector<PackagedAsset>& assets)
{
    m_lastError.clear();

    std::vector<PackagedAsset> result;

    if (!CollectShader(assetsPath, result) || !CollectMaterial(result) || !CollectTexture(assetsPath, result) || !CollectFont(assetsPath, result) || !CollectMeshes(result))
    {
        return false;
    }

    assets = std::move(result);

    return true;
}

bool DefaultAssetCollector::CollectShader(const std::filesystem::path& assetsPath, std::vector<PackagedAsset>& assets)
{
    ShaderAssetData data;

    data.name = DEFAULT_SHADER_NAME;

    const auto shaderPath = assetsPath / "Shaders";

    if (!FileHelper::ReadTextFile(shaderPath / "default.vert.glsl", data.vertexSource))
    {
        return Fail("Could not read default vertex shader");
    }

    if (!FileHelper::ReadTextFile(shaderPath / "default.frag.glsl", data.fragmentSource))
    {
        return Fail("Could not read default fragment shader");
    }

    PackagedAsset asset;

    asset.key = {AssetType::Shader, DEFAULT_SHADER_NAME};

    asset.version = DEPK_SHADER_ASSET_VERSION;

    if (!ShaderAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail("Could not serialize default shader");
    }

    assets.push_back(std::move(asset));

    return true;
}

bool DefaultAssetCollector::CollectMaterial(std::vector<PackagedAsset>& assets)
{
    MaterialAssetData data;

    data.name = DEFAULT_MATERIAL_NAME;
    data.shaderId = DEFAULT_SHADER_NAME;

    data.ambient = glm::vec3(0.2f);
    data.diffuse = glm::vec3(0.8f);
    data.specular = glm::vec3(0.5f);

    data.shininess = 32.0f;

    PackagedAsset asset;

    asset.key = {AssetType::Material, DEFAULT_MATERIAL_NAME};

    asset.version = DEPK_MATERIAL_ASSET_VERSION;

    if (!MaterialAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail("Could not serialize default material");
    }

    asset.dependencies.push_back({AssetType::Shader, data.shaderId});
    assets.push_back(std::move(asset));

    return true;
}

bool DefaultAssetCollector::CollectTexture(const std::filesystem::path& assetsPath, std::vector<PackagedAsset>& assets)
{
    TextureAssetData data;

    data.name = DEFAULT_TEXTURE_NAME;
    data.type = TextureType::Diffuse;

    const auto texturePath = assetsPath / "Textures" / "defaulttexture.jpg";

    if (!FileHelper::ReadBinaryFile(texturePath, data.data))
    {
        return Fail("Could not read default texture");
    }

    PackagedAsset asset;

    asset.key = {AssetType::Texture, DEFAULT_TEXTURE_NAME};

    asset.version = DEPK_TEXTURE_ASSET_VERSION;

    if (!TextureAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail("Could not serialize default texture");
    }

    assets.push_back(std::move(asset));

    return true;
}

bool DefaultAssetCollector::CollectFont(const std::filesystem::path& assetsPath, std::vector<PackagedAsset>& assets)
{
    FontAssetData data;

    data.name = "Roboto-Regular";

    const auto fontPath = assetsPath / "Fonts" / "Roboto-Regular.ttf";

    if (!FileHelper::ReadBinaryFile(fontPath, data.data))
    {
        return Fail("Could not read default font");
    }

    PackagedAsset asset;

    asset.key = {AssetType::Font, "Roboto-Regular"};

    asset.version = DEPK_FONT_ASSET_VERSION;

    if (!FontAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail("Could not serialize default font");
    }

    assets.push_back(std::move(asset));

    return true;
}

bool DefaultAssetCollector::CollectMesh(const std::string& resourceId, Shape shape, std::vector<PackagedAsset>& assets)
{
    MeshGeometry geometry;

    if (!MeshFactory::GenerateGeometry(shape, geometry))
    {
        return Fail("Could not generate default mesh: " + resourceId);
    }

    MeshAssetData data;

    data.name = resourceId;
    data.topology = PrimitiveTopology::Triangles;

    data.vertices = std::move(geometry.vertices);
    data.indices = std::move(geometry.indices);

    data.textureIds.push_back(DEFAULT_TEXTURE_NAME);

    PackagedAsset asset;

    asset.key = {AssetType::Mesh, resourceId};

    asset.version = DEPK_MESH_ASSET_VERSION;

    if (!MeshAssetSerializer::Serialize(data, asset.payload))
    {
        return Fail("Could not serialize default mesh: " + resourceId);
    }

    asset.dependencies.push_back({AssetType::Texture, DEFAULT_TEXTURE_NAME});
    assets.push_back(std::move(asset));

    return true;
}

bool DefaultAssetCollector::CollectMeshes(std::vector<PackagedAsset>& assets)
{
    return CollectMesh(DEFAULT_CUBE_MESH_NAME, Shape::Cube, assets) &&

           CollectMesh(DEFAULT_SPHERE_MESH_NAME, Shape::Sphere, assets) &&

           CollectMesh(DEFAULT_CAPSULE_MESH_NAME, Shape::Capsule, assets) &&

           CollectMesh(DEFAULT_CYLINDER_MESH_NAME, Shape::Cylinder, assets) &&

           CollectMesh(DEFAULT_PLANE_MESH_NAME, Shape::Plane, assets);
}

bool DefaultAssetCollector::Fail(const std::string& message)
{
    m_lastError = message;

    return false;
}

const std::string& DefaultAssetCollector::GetLastError() const noexcept
{
    return m_lastError;
}
