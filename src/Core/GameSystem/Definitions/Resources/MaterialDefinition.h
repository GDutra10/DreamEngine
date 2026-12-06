#ifndef CORE_GAME_SYSTEM_DEFINITIONS_RESOURCES_MATERIAL_DEFINITION_H_
#define CORE_GAME_SYSTEM_DEFINITIONS_RESOURCES_MATERIAL_DEFINITION_H_

#include <glm/glm.hpp>
#include <string>

namespace DreamEngine::Core::GameSystem::Definitions::Resources
{

struct MaterialDefinition
{
    std::string resourceId;
    std::string name;
    std::string shaderId;

    glm::vec3 ambient{0.0f};
    glm::vec3 diffuse{0.0f};
    glm::vec3 specular{0.0f};

    float shininess = 0.0f;
};

}  // namespace DreamEngine::Core::GameSystem::Definitions::Resources
#endif