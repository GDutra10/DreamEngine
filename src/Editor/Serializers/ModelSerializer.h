#ifndef EDITOR_SERIALIZERS_MODEL_SERIALIZER_H_
#define EDITOR_SERIALIZERS_MODEL_SERIALIZER_H_

#include <string>
#include <fstream>
#include <istream>
#include <nlohmann/json.hpp>

#include "../AssetManagement/Definitions/ModelDefinition.h"
#include "../AssetManagement/Definitions/ModelMetadata.h"
#include "../Models/Model.h"

namespace DreamEngine::Editor::Serializers
{
using namespace DreamEngine::Editor::Models;
using namespace DreamEngine::Editor::AssetManagement::Definitions;
class ModelSerializer
{
   public:
    static std::string Serialize(const Model& model);
    static Model& Deserialize(std::ifstream& stream);
    static bool DeserializeDefinition(std::istream& stream, ModelDefinition& definition);
    static bool DeserializeMetadata(std::istream& stream, ModelMetadata& metadata);
   private:
    static bool DeserializeMeshDefinition(const nlohmann::json& jsonMesh, MeshDefinition& definition);
    static bool DeserializeTextureDefinition(const nlohmann::json& jsonTexture, TextureDefinition& definition);
    static bool DeserializeVertex(const nlohmann::json& jsonVertex, Vertex& vertex);
};

}  // namespace DreamEngine::Editor::Serializers
#endif