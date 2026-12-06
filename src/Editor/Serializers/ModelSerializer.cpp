#include "ModelSerializer.h"
#include "Application.h"

#include <fstream>
#include <nlohmann/json.hpp>
#include <cmath>
#include <utility>

#include "../../Core/EngineDefine.h"

using json = nlohmann::json;
using namespace DreamEngine::Editor::Serializers;
using namespace DreamEngine::Editor::AssetManagement::Definitions;

std::string ModelSerializer::Serialize(const Model& model)
{
    json j;

    for (Mesh* mesh : model.meshes)
    {
        json jMesh;
        jMesh["Name"] = mesh->name;
        jMesh["ResourceId"] = mesh->resourceId;
        jMesh["Topology"] = static_cast<uint32_t>(mesh->topology);

        // Serialize indices
        jMesh["Indices"] = mesh->indices;

        // Serialize vertices
        for (Vertex& vertex : mesh->vertices)
        {
            json jVertex;
            jVertex["Position"] = {{"X", vertex.position.x}, {"Y", vertex.position.y}, {"Z", vertex.position.z}};
            jVertex["Normal"] = {{"X", vertex.normal.x}, {"Y", vertex.normal.y}, {"Z", vertex.normal.z}};
            jVertex["TexCoords"] = {{"X", vertex.texCoords.x}, {"Y", vertex.texCoords.y}};
            jMesh["Vertices"].push_back(jVertex);
        }

        // Serialize textures
        if (mesh->textures.empty())
            jMesh["Textures"] = json::array();

        for (Texture* texture : mesh->textures)
        {
            json jTexture;
            jTexture["ResourceId"] = texture->resourceId;
            jTexture["Name"] = texture->name;
            jTexture["Type"] = texture->type;
            jTexture["Path"] = texture->path;
            jMesh["Textures"].push_back(jTexture);
        }

        j["Meshes"].push_back(jMesh);
    }

    return j.dump(4);  // Pretty print with 4 spaces
}

Model& ModelSerializer::Deserialize(std::ifstream& stream)
{
    json j;
    stream >> j;

    Model* model = new Model();

    for (const auto& jMesh : j["Meshes"])
    {
        Mesh* mesh = Core::Application::Instance().GetRenderAPI()->CreateMesh({}, {}, {});
        mesh->name = jMesh["Name"];
        mesh->resourceId = jMesh["ResourceId"];
        mesh->topology = static_cast<PrimitiveTopology>(jMesh.value("Topology", static_cast<uint32_t>(PrimitiveTopology::Triangles)));

        // Deserialize indices
        for (const auto& index : jMesh["Indices"])
        {
            mesh->indices.push_back(index);
        }

        // Deserialize vertices
        for (const auto& jVertex : jMesh["Vertices"])
        {
            Vertex vertex;
            vertex.position.x = jVertex["Position"]["X"];
            vertex.position.y = jVertex["Position"]["Y"];
            vertex.position.z = jVertex["Position"]["Z"];
            vertex.normal.x = jVertex["Normal"]["X"];
            vertex.normal.y = jVertex["Normal"]["Y"];
            vertex.normal.z = jVertex["Normal"]["Z"];
            vertex.texCoords.x = jVertex["TexCoords"]["X"];
            vertex.texCoords.y = jVertex["TexCoords"]["Y"];
            mesh->vertices.push_back(vertex);
        }

        // Deserialize textures
        for (const auto& jTexture : jMesh["Textures"])
        {
            Texture* texture = new Texture(nullptr);
            texture->resourceId = jTexture["ResourceId"];
            texture->name = jTexture["Name"];
            texture->type = jTexture["Type"];
            texture->path = jTexture["Path"];
            mesh->textures.push_back(texture);
        }

        model->meshes.push_back(mesh);
    }

    return *model;
}

bool ModelSerializer::DeserializeDefinition(std::istream& stream, ModelDefinition& definition)
{
    if (!stream.good())
        return false;

    ModelDefinition result;

    try
    {
        const auto jsonModel = nlohmann::json::parse(stream);

        if (!jsonModel.is_object())
            return false;

        const auto& jsonMeshes = jsonModel.at("Meshes");

        if (!jsonMeshes.is_array() || jsonMeshes.empty())
            return false;

        result.meshes.reserve(jsonMeshes.size());

        for (const auto& jsonMesh : jsonMeshes)
        {
            MeshDefinition mesh;

            if (!DeserializeMeshDefinition(jsonMesh, mesh))
                return false;

            result.meshes.push_back(std::move(mesh));
        }
    }
    catch (const nlohmann::json::exception&)
    {
        return false;
    }

    if (stream.bad())
        return false;

    definition = std::move(result);

    return true;
}

bool ModelSerializer::DeserializeMetadata(std::istream& stream, ModelMetadata& metadata)
{
    if (!stream.good())
        return false;

    ModelMetadata result;

    try
    {
        const auto jsonModel = nlohmann::json::parse(stream);

        if (!jsonModel.is_object())
            return false;

        const auto& jsonMeshes = jsonModel.at("Meshes");

        if (!jsonMeshes.is_array() || jsonMeshes.empty())
            return false;

        result.meshes.reserve(jsonMeshes.size());

        for (const auto& jsonMesh : jsonMeshes)
        {
            MeshMetadata mesh;

            jsonMesh.at("ResourceId").get_to(mesh.resourceId);

            jsonMesh.at("Name").get_to(mesh.name);

            if (mesh.resourceId.empty() || mesh.resourceId.size() > DEPK_MAX_RESOURCE_ID_LENGTH)
            {
                return false;
            }

            result.meshes.push_back(std::move(mesh));

            const auto& jsonTextures = jsonMesh.at("Textures");

            if (!jsonTextures.is_array())
                return false;

            for (const auto& jsonTexture : jsonTextures)
            {
                TextureDefinition texture;

                if (!DeserializeTextureDefinition(jsonTexture, texture))
                {
                    return false;
                }

                result.textures.push_back(std::move(texture));
            }
        }
    }
    catch (const nlohmann::json::exception&)
    {
        return false;
    }

    if (stream.bad())
        return false;

    metadata = std::move(result);

    return true;
}

bool ModelSerializer::DeserializeVertex(const nlohmann::json& jsonVertex, Vertex& vertex)
{
    Vertex result{};

    const auto& position = jsonVertex.at("Position");
    const auto& normal = jsonVertex.at("Normal");
    const auto& texCoords = jsonVertex.at("TexCoords");

    position.at("X").get_to(result.position.x);
    position.at("Y").get_to(result.position.y);
    position.at("Z").get_to(result.position.z);

    normal.at("X").get_to(result.normal.x);
    normal.at("Y").get_to(result.normal.y);
    normal.at("Z").get_to(result.normal.z);

    texCoords.at("X").get_to(result.texCoords.x);
    texCoords.at("Y").get_to(result.texCoords.y);

    if (!std::isfinite(result.position.x) || !std::isfinite(result.position.y) || !std::isfinite(result.position.z) || !std::isfinite(result.normal.x) ||
        !std::isfinite(result.normal.y) || !std::isfinite(result.normal.z) || !std::isfinite(result.texCoords.x) || !std::isfinite(result.texCoords.y))
    {
        return false;
    }

    result.tangent = glm::vec3(0.0f);
    result.bitangent = glm::vec3(0.0f);

    for (int i = 0; i < MAX_BONE_INFLUENCE; ++i)
    {
        result.boneIDs[i] = -1;
        result.weights[i] = 0.0f;
    }

    vertex = result;

    return true;
}

bool ModelSerializer::DeserializeTextureDefinition(const nlohmann::json& jsonTexture, TextureDefinition& definition)
{
    TextureDefinition result;

    jsonTexture.at("ResourceId").get_to(result.resourceId);

    jsonTexture.at("Name").get_to(result.name);

    jsonTexture.at("Path").get_to(result.path);

    const auto& jsonType = jsonTexture.at("Type");

    if (!jsonType.is_number_integer())
        return false;

    const auto type = jsonType.get<int64_t>();

    switch (type)
    {
        case static_cast<int64_t>(TextureType::Diffuse):
        case static_cast<int64_t>(TextureType::Specular):
        case static_cast<int64_t>(TextureType::Normal):
        case static_cast<int64_t>(TextureType::Height):
            result.type = static_cast<TextureType>(type);
            break;

        default:
            return false;
    }

    if (result.resourceId.empty() || result.resourceId.size() > DEPK_MAX_RESOURCE_ID_LENGTH || result.path.empty())
    {
        return false;
    }

    definition = std::move(result);

    return true;
}

bool ModelSerializer::DeserializeMeshDefinition(const nlohmann::json& jsonMesh, MeshDefinition& definition)
{
    MeshDefinition result;

    jsonMesh.at("ResourceId").get_to(result.resourceId);

    jsonMesh.at("Name").get_to(result.name);

    if (result.resourceId.empty() || result.resourceId.size() > DEPK_MAX_RESOURCE_ID_LENGTH)
    {
        return false;
    }

    // Backward compatibility with existing model files.
    if (jsonMesh.contains("Topology"))
    {
        const auto& jsonTopology = jsonMesh.at("Topology");

        if (!jsonTopology.is_number_integer())
            return false;

        const auto topology = jsonTopology.get<int64_t>();

        switch (topology)
        {
            case static_cast<int64_t>(PrimitiveTopology::Triangles):
            case static_cast<int64_t>(PrimitiveTopology::Lines):
                result.topology = static_cast<PrimitiveTopology>(topology);
                break;

            default:
                return false;
        }
    }

    const auto& jsonVertices = jsonMesh.at("Vertices");
    const auto& jsonIndices = jsonMesh.at("Indices");
    const auto& jsonTextures = jsonMesh.at("Textures");

    if (!jsonVertices.is_array() || !jsonIndices.is_array() || !jsonTextures.is_array())
    {
        return false;
    }

    if (jsonVertices.empty() || jsonIndices.empty())
        return false;

    // Vertices
    result.vertices.reserve(jsonVertices.size());

    for (const auto& jsonVertex : jsonVertices)
    {
        Vertex vertex{};

        if (!DeserializeVertex(jsonVertex, vertex))
            return false;

        result.vertices.push_back(vertex);
    }

    // Indices
    result.indices.reserve(jsonIndices.size());

    for (const auto& jsonIndex : jsonIndices)
    {
        if (!jsonIndex.is_number_integer())
            return false;

        if (!jsonIndex.is_number_unsigned() && jsonIndex.get<int64_t>() < 0)
        {
            return false;
        }

        const auto index = jsonIndex.get<uint64_t>();

        if (index > UINT32_MAX || index >= result.vertices.size())
        {
            return false;
        }

        result.indices.push_back(static_cast<uint32_t>(index));
    }

    // Primitive topology validation
    if (result.topology == PrimitiveTopology::Triangles && result.indices.size() % 3 != 0)
    {
        return false;
    }

    if (result.topology == PrimitiveTopology::Lines && result.indices.size() % 2 != 0)
    {
        return false;
    }

    // Texture definitions
    result.textures.reserve(jsonTextures.size());

    for (const auto& jsonTexture : jsonTextures)
    {
        TextureDefinition texture;

        if (!DeserializeTextureDefinition(jsonTexture, texture))
        {
            return false;
        }

        result.textures.push_back(std::move(texture));
    }

    definition = std::move(result);

    return true;
}

