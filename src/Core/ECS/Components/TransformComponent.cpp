#include "TransformComponent.h"
#include <cmath>
#include <glm/gtx/euler_angles.hpp>
#include "glm/gtx/quaternion.hpp"


using namespace DreamEngine::Core::ECS::Components;

TransformComponent::TransformComponent(const glm::vec3& position)
{
    transform = glm::mat4(1.0f); 
    // TODO: Test transform = glm::translate(glm::mat4(1.0f), position);
}

TransformComponent::TransformComponent(
    const glm::vec3& position,
    const glm::vec3& scale,
    const glm::vec3& rotation)
{
    transform = glm::mat4(1.0f);

    /*
    TODO: Test 
    SetPosition(position);
    SetRotation(rotation);
    SetScale(scale);
    */
}

glm::vec3 TransformComponent::GetPosition()
{
    return { transform[3][0], transform[3][1], transform[3][2] };
}

glm::vec3 TransformComponent::GetScale()
{
    float scaleX = glm::length(glm::vec3(transform[0])); // Length of X-axis vector
    float scaleY = glm::length(glm::vec3(transform[1])); // Length of Y-axis vector
    float scaleZ = glm::length(glm::vec3(transform[2])); // Length of Z-axis vector

    return { scaleX, scaleY, scaleZ };
}

glm::vec3 TransformComponent::GetRotation()
{
    constexpr float epsilon = 0.000001f;

    const glm::vec3 scale = GetScale();

    if (scale.x <= epsilon || scale.y <= epsilon || scale.z <= epsilon)
        return glm::vec3(0.0f);

    glm::mat4 rotationMatrix(1.0f);
    rotationMatrix[0] = glm::vec4(glm::vec3(transform[0]) / scale.x, 0.0f);
    rotationMatrix[1] = glm::vec4(glm::vec3(transform[1]) / scale.y, 0.0f);
    rotationMatrix[2] = glm::vec4(glm::vec3(transform[2]) / scale.z, 0.0f);

    glm::vec3 eulerAngles;
    glm::extractEulerAngleYXZ(rotationMatrix, eulerAngles.y, eulerAngles.x, eulerAngles.z);

    return glm::degrees(eulerAngles);
}

glm::vec3 TransformComponent::GetForward() const
{
    return -glm::normalize(glm::vec3(transform[2]));
}

glm::vec3 TransformComponent::GetUp() const
{
    return glm::normalize(glm::vec3(transform[1]));
}

glm::vec3 TransformComponent::GetRight() const
{
    return glm::normalize(glm::vec3(transform[0]));
}

void TransformComponent::SetTransform(const glm::mat4& transform)
{
    this->transform = transform;
}

void TransformComponent::SetPosition(const glm::vec3& position)
{
    transform[3] = glm::vec4(position, 1.0f);
}

void TransformComponent::SetScale(const glm::vec3& scale)
{
    constexpr float epsilon = 0.000001f;

    // Preserve the current rotation.
    const glm::vec3 currentScale = GetScale();

    if (currentScale.x <= epsilon || currentScale.y <= epsilon || currentScale.z <= epsilon)
        return;

    // Only support positive, non-degenerate scales for now.
    if (!std::isfinite(scale.x) || !std::isfinite(scale.y) || !std::isfinite(scale.z) || scale.x <= epsilon || scale.y <= epsilon || scale.z <= epsilon)
        return;

    transform[0] *= scale.x / currentScale.x;
    transform[1] *= scale.y / currentScale.y;
    transform[2] *= scale.z / currentScale.z;
}

void TransformComponent::SetRotation(const glm::vec3& rotation)
{
    const glm::vec3 radians = glm::radians(rotation);  // Convert degrees to radians
    const glm::mat4 rotMatrix = glm::eulerAngleYXZ(radians.y, radians.x, radians.z);

    KeepOtherDataAndApplyRotation(rotMatrix);
}

void TransformComponent::SetRotation(const glm::quat& rotation)
{
    // Create a rotation matrix from the quaternion
    const glm::mat4 rotMatrix = glm::toMat4(rotation);

    KeepOtherDataAndApplyRotation(rotMatrix);
}

void TransformComponent::KeepOtherDataAndApplyRotation(const glm::mat4& rotMatrix)
{
    // Keep the existing scale and translation
    const glm::vec3 scale(glm::length(glm::vec3(transform[0])),
                          glm::length(glm::vec3(transform[1])),
                          glm::length(glm::vec3(transform[2])));
    const glm::vec3 position(transform[3]);

    // Recompose the matrix with the new rotation
    transform = glm::mat4(1.0f);  // Reset to identity matrix
    transform = glm::translate(transform, position);  // Apply translation
    transform *= rotMatrix;                           // Apply the new rotation
    transform[0] *= scale.x;                          // Apply scale
    transform[1] *= scale.y;                          // Apply scale
    transform[2] *= scale.z;                          // Apply scale
}

