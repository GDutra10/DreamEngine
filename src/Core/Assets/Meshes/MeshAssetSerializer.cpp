#include "MeshAssetSerializer.h"

#include <cmath>
#include <limits>
#include <utility>

#include "../../EngineDefine.h"
#include "../../IO/BinaryReader.h"
#include "../../IO/BinaryWriter.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::Assets::Meshes;

bool MeshAssetSerializer::IsValidTopology(uint32_t topology)
{
    switch (static_cast<PrimitiveTopology>(topology))
    {
        case PrimitiveTopology::Triangles:
        case PrimitiveTopology::Lines:
            return true;

        default:
            return false;
    }
}

bool MeshAssetSerializer::ValidateVertex(const Vertex& vertex)
{
    return std::isfinite(vertex.position.x) && 
        std::isfinite(vertex.position.y) && 
        std::isfinite(vertex.position.z) &&
        std::isfinite(vertex.normal.x) && 
        std::isfinite(vertex.normal.y) && 
        std::isfinite(vertex.normal.z) &&
        std::isfinite(vertex.texCoords.x) && 
        std::isfinite(vertex.texCoords.y);
}

bool MeshAssetSerializer::Validate(const MeshAssetData& asset)
{
    if (asset.name.size() > DEPK_MESH_MAX_NAME_LENGTH)
        return false;

    if (!IsValidTopology(static_cast<uint32_t>(asset.topology)))
    {
        return false;
    }

    if (asset.vertices.empty() || asset.indices.empty())
        return false;

    const auto maxCount = std::numeric_limits<uint32_t>::max();

    if (asset.vertices.size() > maxCount || asset.indices.size() > maxCount || asset.textureIds.size() > maxCount)
    {
        return false;
    }

    switch (asset.topology)
    {
        case PrimitiveTopology::Triangles:
            if (asset.indices.size() % 3 != 0)
                return false;
            break;

        case PrimitiveTopology::Lines:
            if (asset.indices.size() % 2 != 0)
                return false;
            break;

        default:
            return false;
    }

    for (const Vertex& vertex : asset.vertices)
    {
        if (!ValidateVertex(vertex))
            return false;
    }

    for (uint32_t index : asset.indices)
    {
        if (index >= asset.vertices.size())
            return false;
    }

    for (const std::string& textureId : asset.textureIds)
    {
        if (textureId.empty() || textureId.size() > DEPK_MAX_RESOURCE_ID_LENGTH)
        {
            return false;
        }
    }

    return true;
}

bool MeshAssetSerializer::WriteVertices(BinaryWriter& writer, const std::vector<Vertex>& vertices)
{
    if (!writer.WriteUInt32(static_cast<uint32_t>(vertices.size())))
    {
        return false;
    }

    for (const Vertex& vertex : vertices)
    {
        if (!writer.WriteFloat(vertex.position.x) || !writer.WriteFloat(vertex.position.y) || !writer.WriteFloat(vertex.position.z) ||

            !writer.WriteFloat(vertex.normal.x) || !writer.WriteFloat(vertex.normal.y) || !writer.WriteFloat(vertex.normal.z) ||

            !writer.WriteFloat(vertex.texCoords.x) || !writer.WriteFloat(vertex.texCoords.y))
        {
            return false;
        }
    }

    return true;
}

bool MeshAssetSerializer::WriteIndices(BinaryWriter& writer, const std::vector<uint32_t>& indices)
{
    if (!writer.WriteUInt32(static_cast<uint32_t>(indices.size())))
    {
        return false;
    }

    for (uint32_t index : indices)
    {
        if (!writer.WriteUInt32(index))
            return false;
    }

    return true;
}

bool MeshAssetSerializer::WriteTextureIds(BinaryWriter& writer, const std::vector<std::string>& textureIds)
{
    if (!writer.WriteUInt32(static_cast<uint32_t>(textureIds.size())))
    {
        return false;
    }

    for (const std::string& textureId : textureIds)
    {
        if (!writer.WriteString(textureId))
            return false;
    }

    return true;
}

bool MeshAssetSerializer::ReadVertices(BinaryReader& reader, std::vector<Vertex>& vertices)
{
    uint32_t count = 0;

    if (!reader.ReadUInt32(count))
        return false;

    if (count == 0 || count > vertices.max_size())
        return false;

    uint64_t position = 0;

    if (!reader.GetPosition(position))
        return false;

    const uint64_t size = reader.GetSize();

    if (position > size)
        return false;

    const uint64_t remaining = size - position;

    if (count > remaining / DEPK_MESH_VERTEX_SIZE)
        return false;

    vertices.resize(count);

    for (Vertex& vertex : vertices)
    {
        if (!reader.ReadFloat(vertex.position.x) || !reader.ReadFloat(vertex.position.y) || !reader.ReadFloat(vertex.position.z) ||

            !reader.ReadFloat(vertex.normal.x) || !reader.ReadFloat(vertex.normal.y) || !reader.ReadFloat(vertex.normal.z) ||

            !reader.ReadFloat(vertex.texCoords.x) || !reader.ReadFloat(vertex.texCoords.y))
        {
            return false;
        }

        // Attributes not represented by Mesh V1.
        vertex.tangent = glm::vec3(0.0f);
        vertex.bitangent = glm::vec3(0.0f);

        for (int i = 0; i < MAX_BONE_INFLUENCE; ++i)
        {
            vertex.boneIDs[i] = -1;
            vertex.weights[i] = 0.0f;
        }
    }

    return true;
}

bool MeshAssetSerializer::ReadIndices(BinaryReader& reader, std::vector<uint32_t>& indices)
{
    uint32_t count = 0;

    if (!reader.ReadUInt32(count))
        return false;

    if (count == 0 || count > indices.max_size())
        return false;

    uint64_t position = 0;

    if (!reader.GetPosition(position))
        return false;

    const uint64_t size = reader.GetSize();

    if (position > size)
        return false;

    const uint64_t remaining = size - position;

    if (count > remaining / DEPK_MESH_INDEX_SIZE)
        return false;

    indices.resize(count);

    for (uint32_t& index : indices)
    {
        if (!reader.ReadUInt32(index))
            return false;
    }

    return true;
}

bool MeshAssetSerializer::ReadTextureIds(BinaryReader& reader, std::vector<std::string>& textureIds)
{
    uint32_t count = 0;

    if (!reader.ReadUInt32(count))
        return false;

    if (count > textureIds.max_size())
        return false;

    uint64_t position = 0;

    if (!reader.GetPosition(position))
        return false;

    const uint64_t size = reader.GetSize();

    if (position > size)
        return false;

    const uint64_t remaining = size - position;

    // Each ID requires at least four bytes for its
    // length and one byte for its content.
    if (count > remaining / 5u)
        return false;

    for (uint32_t i = 0; i < count; ++i)
    {
        std::string textureId;

        if (!reader.ReadString(textureId, DEPK_MAX_RESOURCE_ID_LENGTH))
        {
            return false;
        }

        if (textureId.empty())
            return false;

        textureIds.push_back(std::move(textureId));
    }

    return true;
}

bool MeshAssetSerializer::Serialize(const MeshAssetData& asset, std::vector<uint8_t>& payload)
{
    if (!Validate(asset))
        return false;

    BinaryWriter writer;

    if (!writer.OpenMemory())
        return false;

    if (!writer.WriteString(asset.name) || !writer.WriteUInt32(static_cast<uint32_t>(asset.topology)) || !WriteVertices(writer, asset.vertices) ||
        !WriteIndices(writer, asset.indices) || !WriteTextureIds(writer, asset.textureIds))
    {
        return false;
    }

    return writer.TakeBuffer(payload);
}

bool MeshAssetSerializer::Deserialize(std::span<const uint8_t> payload, uint32_t version, MeshAssetData& asset)
{
    if (version != DEPK_MESH_ASSET_VERSION)
        return false;

    BinaryReader reader;

    if (!reader.OpenMemory(payload))
        return false;

    MeshAssetData result;

    uint32_t topology = 0;

    if (!reader.ReadString(result.name, DEPK_MESH_MAX_NAME_LENGTH) || !reader.ReadUInt32(topology))
    {
        return false;
    }

    if (!IsValidTopology(topology))
        return false;

    result.topology = static_cast<PrimitiveTopology>(topology);

    if (!ReadVertices(reader, result.vertices) || !ReadIndices(reader, result.indices) || !ReadTextureIds(reader, result.textureIds))
    {
        return false;
    }

    uint64_t position = 0;

    if (!reader.GetPosition(position))
        return false;

    if (position != reader.GetSize())
        return false;

    if (!Validate(result))
        return false;

    if (!reader.Close())
        return false;

    asset = std::move(result);

    return true;
}
