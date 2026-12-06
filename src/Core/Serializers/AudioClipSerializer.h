#ifndef CORE_SERIALIZERS_AUDIO_SERIALIZER_H_
#define CORE_SERIALIZERS_AUDIO_SERIALIZER_H_

#include <fstream>
#include <istream>
#include <nlohmann/json.hpp>
#include <string>

#include "../Audio/AudioClip.h"
#include "../GameSystem/Definitions/Resources/AudioClipDefinition.h"

namespace DreamEngine::Core::Serializers
{

using namespace DreamEngine::Core::Audio;
using namespace DreamEngine::Core::GameSystem::Definitions::Resources;

using json = nlohmann::json;

class CORE_API AudioClipSerializer
{
   public:
    static json Serialize(const AudioClip& audio);
    static AudioClip* Deserialize(std::ifstream& stream);
    static bool DeserializeDefinition(std::istream& stream, AudioClipDefinition& definition);
};

}  // namespace DreamEngine::Core::Serializers
#endif