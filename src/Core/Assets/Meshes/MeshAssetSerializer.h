#ifndef CORE_ASSETS_MESHES_MESH_ASSET_SERIALIZER_H_
#define CORE_ASSETS_MESHES_MESH_ASSET_SERIALIZER_H_

#include <cstdint>
#include <span>
#include <vector>

#include "../../CoreExport.h"
#include "MeshAssetData.h"

namespace DreamEngine::Core::IO
{
class BinaryWriter;
class BinaryReader;
}  // namespace DreamEngine::Core::IO

namespace DreamEngine::Core::Assets::Meshes
{

class CORE_API MeshAssetSerializer final
{
   public:
    static bool Serialize(const MeshAssetData& asset, std::vector<uint8_t>& payload);

    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, MeshAssetData& asset);

   private:
    static bool Validate(const MeshAssetData& asset);

    static bool ValidateVertex(const Render::Vertex& vertex);

    static bool IsValidTopology(uint32_t topology);

    static bool WriteVertices(IO::BinaryWriter& writer, const std::vector<Render::Vertex>& vertices);

    static bool WriteIndices(IO::BinaryWriter& writer, const std::vector<uint32_t>& indices);

    static bool WriteTextureIds(IO::BinaryWriter& writer, const std::vector<std::string>& textureIds);

    static bool ReadVertices(IO::BinaryReader& reader, std::vector<Render::Vertex>& vertices);

    static bool ReadIndices(IO::BinaryReader& reader, std::vector<uint32_t>& indices);

    static bool ReadTextureIds(IO::BinaryReader& reader, std::vector<std::string>& textureIds);
};

}  // namespace DreamEngine::Core::Assets::Meshes
#endif