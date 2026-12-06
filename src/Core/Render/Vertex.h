#ifndef CORE_RENDER_VERTEX_H_
#define CORE_RENDER_VERTEX_H_

#define MAX_BONE_INFLUENCE 4

#include "../../Vendors/glm/glm/glm.hpp"

#include "CoreExport.h"

namespace DreamEngine::Core::Render
{
class CORE_API Vertex
{
public:
    glm::vec3 position{0.0f};
    glm::vec3 normal{0.0f};
    glm::vec2 texCoords{0.0f};
    glm::vec3 tangent{0.0f};
    glm::vec3 bitangent{0.0f};
    //bone indexes which will influence this vertex
    int boneIDs[MAX_BONE_INFLUENCE]{-1, -1, -1, -1};
    //weights from each bone
    float weights[MAX_BONE_INFLUENCE]{};
};
}  // namespace DreamEngine::Core::Render
#endif