#ifndef CORE_SERIALIZERS_MATERIAL_SERIALIZER_H_
#define CORE_SERIALIZERS_MATERIAL_SERIALIZER_H_

#include <fstream>
#include <istream>
#include <string>

#include "../GameSystem/Definitions/Resources/MaterialDefinition.h"
#include "../Render/Material.h"

namespace DreamEngine::Core::Serializers
{

using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::GameSystem::Definitions::Resources;

class CORE_API MaterialSerializer
{
   public:
    static std::string Serialize(const Material& material);
    static Material* Deserialize(std::ifstream& stream);
    static bool DeserializeDefinition(std::istream& stream, MaterialDefinition& definition);
};

}  // namespace DreamEngine::Core::Serializers
#endif