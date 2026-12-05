#ifndef CORE_GAME_SYSTEM_DEFINITIONS_RESOURCES_AUDIO_CLIP_DEFINITION_H_
#define CORE_GAME_SYSTEM_DEFINITIONS_RESOURCES_AUDIO_CLIP_DEFINITION_H_

#include <string>

namespace DreamEngine::Core::GameSystem::Definitions::Resources
{

struct AudioClipDefinition
{
    std::string resourceId;
    std::string name;
    std::string filePath;
};

}  // namespace DreamEngine::Core::GameSystem::Definitions::Resources
#endif