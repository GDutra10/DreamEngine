#ifndef CORE_ASSETS_MATERIALS_MATERIAL_ASSET_DATA_H_
#define CORE_ASSETS_MATERIALS_MATERIAL_ASSET_DATA_H_

#include <glm/glm.hpp>
#include <string>

namespace DreamEngine::Core::Assets::Materials
{

struct MaterialAssetData
{
    std::string name;
    std::string shaderId;

    glm::vec3 ambient{0.0f};
    glm::vec3 diffuse{0.0f};
    glm::vec3 specular{0.0f};

    float shininess = 0.0f;
};

}  // namespace DreamEngine::Core::Assets::Materials
#endif