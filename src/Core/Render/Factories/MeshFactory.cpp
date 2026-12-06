#include "MeshFactory.h"

#include <utility>

#include "../RenderType.h"
#include "../OpenGL/OpenGLMesh.h"
#include "../Helpers/RenderTypeHelper.h"
#include "../../Application.h"
#include "../../Loggers/Logger.h"
#include "../../Resources/ResourceManager.h"
#include "../../EngineDefine.h"
#include "Math/Math.h"

using namespace DreamEngine::Core;
using namespace DreamEngine::Core::Loggers;
using namespace DreamEngine::Core::Render;
using namespace DreamEngine::Core::Render::Helpers;
using namespace DreamEngine::Core::Render::Factories;
using namespace DreamEngine::Core::Render::OpenGL;
using namespace DreamEngine::Core::Resources;


Mesh* MeshFactory::CreateMesh(Shape shape, PrimitiveTopology topology)
{
    MeshGeometry geometry;

    if (!GenerateGeometry(shape, geometry))
    {
        Logger::LogError<MeshFactory>("Could not generate mesh geometry");

        return nullptr;
    }

    Mesh* mesh = GetMesh();

    if (mesh == nullptr)
        return nullptr;

    mesh->vertices = std::move(geometry.vertices);
    mesh->indices = std::move(geometry.indices);
    mesh->topology = topology;

    mesh->textures.push_back(ResourceManager::Instance().GetTexture(DEFAULT_TEXTURE_NAME));

    return mesh;
}

bool MeshFactory::GenerateGeometry(Shape shape, MeshGeometry& geometry)
{
    MeshGeometry result;

    switch (shape)
    {
        case Shape::Cube:
            SetCubeMesh(result);
            break;

        case Shape::Sphere:
            SetSphereMesh(result);
            break;

        case Shape::Capsule:
            SetCapsuleMesh(result, 0.5f, 2.0f, 32);
            break;

        case Shape::Cylinder:
            SetCylinderMesh(result);
            break;

        case Shape::Plane:
            SetPlaneMesh(result);
            break;

        case Shape::WireCube:
            SetWireCubeMesh(result);
            break;

        default:
            return false;
    }

    if (result.vertices.empty() || result.indices.empty())
    {
        return false;
    }

    geometry = std::move(result);

    return true;
}

Mesh* MeshFactory::GetMesh()
{
    Mesh* mesh = nullptr;
    const RenderType renderType = Application::Instance().GetRenderType();

    switch (renderType)
    {
        case openGL:
            mesh = new OpenGLMesh({},{},{});
            break;
        case vulkan:
        default:
            Loggers::Logger::LogError<Mesh>(
                "Mesh for render type '" + RenderTypeHelper::ToString(renderType) + "' not found!");
    }

    return mesh;
}

void MeshFactory::SetCubeMesh(MeshGeometry& geometry)
{
    geometry.indices = {
        // Back (-Z)
        0, 2, 1,  0, 3, 2,
        // Front (+Z)
        4, 5, 6,  4, 6, 7,
        // Left (-X)
        8,10, 9,  8,11,10,
        // Right (+X)
        12,13,14, 12,14,15,
        // Bottom (-Y)
        16,17,18, 16,18,19,
        // Top (+Y)
        20,22,21, 20,23,22
    };

    geometry.vertices = {
        // Back face
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},  // Bottom-left-back
        {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},   // Bottom-right-back
        {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},    // Top-right-back
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},   // Top-left-back

        // Front face
        {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},  // Bottom-left-front
        {{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},   // Bottom-right-front
        {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},    // Top-right-front
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},   // Top-left-front

        // Left face
        {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},  // Bottom-left-back
        {{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},   // Top-left-back
        {{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},    // Top-left-front
        {{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},   // Bottom-left-front

        // Right face
        {{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},  // Bottom-right-back
        {{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},   // Top-right-back
        {{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},    // Top-right-front
        {{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},   // Bottom-right-front

        // Bottom face
        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},  // Bottom-left-back
        {{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},   // Bottom-right-back
        {{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},    // Bottom-right-front
        {{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},   // Bottom-left-front

        // Top face
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},  // Top-left-back
        {{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},   // Top-right-back
        {{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},    // Top-right-front
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}}    // Top-left-front
    };
}

void MeshFactory::SetSphereMesh(MeshGeometry& geometry, const int latitudeSegments, const int longitudeSegments)
{
    for (int lat = 0; lat <= latitudeSegments; ++lat)
    {
        const float theta = lat * M_PI / latitudeSegments;  // Latitude angle
        const float sinTheta = sin(theta);
        const float cosTheta = cos(theta);

        for (int lon = 0; lon <= longitudeSegments; ++lon)
        {
            const float phi = lon * 2 * M_PI / longitudeSegments;  // Longitude angle
            const float sinPhi = sin(phi);
            const float cosPhi = cos(phi);

            glm::vec3 position(sinTheta * cosPhi, cosTheta, sinTheta * sinPhi);
            glm::vec3 normal = glm::normalize(position);
            glm::vec2 uv((float)lon / longitudeSegments, (float)lat / latitudeSegments);

            geometry.vertices.push_back({position, normal, uv});
        }
    }

    for (int lat = 0; lat < latitudeSegments; ++lat)
    {
        for (int lon = 0; lon < longitudeSegments; ++lon)
        {
            const int first = lat * (longitudeSegments + 1) + lon;
            const int second = first + longitudeSegments + 1;

            geometry.indices.push_back(first);
            geometry.indices.push_back(second);
            geometry.indices.push_back(first + 1);

            geometry.indices.push_back(second);
            geometry.indices.push_back(second + 1);
            geometry.indices.push_back(first + 1);
        }
    }
}

void MeshFactory::SetCapsuleMesh(MeshGeometry& geometry, const float radius, const float height, const int segments)
{
    const int latSegments = segments / 2;
    const int lonSegments = segments;

    const float cylinderHeight = height - (2.0f * radius);
    const float halfCylinderHeight = cylinderHeight / 2.0f;

    const int vertexCountPerCircle = lonSegments + 1;

    // === Bottom Hemisphere ===

    for (int lat = 0; lat <= latSegments; ++lat)
    {
        const float v = static_cast<float>(lat) / latSegments;
        const float theta = v * (M_PI / 2.0f);

        const float sinTheta = sin(theta);
        const float cosTheta = cos(theta);

        for (int lon = 0; lon <= lonSegments; ++lon)
        {
            const float u = static_cast<float>(lon) / lonSegments;
            const float phi = u * 2.0f * M_PI;

            const float sinPhi = sin(phi);
            const float cosPhi = cos(phi);

            const glm::vec3 normal(sinTheta * cosPhi, -cosTheta, sinTheta * sinPhi);

            const glm::vec3 position = glm::vec3(0.0f, -halfCylinderHeight, 0.0f) + normal * radius;

            const glm::vec2 uv(u, v / 2.0f);

            geometry.vertices.push_back({position, normal, uv});
        }
    }

    // === Cylinder Body ===

    for (int i = 0; i <= 1; ++i)
    {
        const float y = -halfCylinderHeight + i * cylinderHeight;

        for (int lon = 0; lon <= lonSegments; ++lon)
        {
            const float u = static_cast<float>(lon) / lonSegments;
            const float phi = u * 2.0f * M_PI;

            const float sinPhi = sin(phi);
            const float cosPhi = cos(phi);

            const glm::vec3 normal(cosPhi, 0.0f, sinPhi);

            const glm::vec3 position(radius * cosPhi, y, radius * sinPhi);

            const glm::vec2 uv(u, 0.5f + i * 0.5f);

            geometry.vertices.push_back({position, normal, uv});
        }
    }

    // === Top Hemisphere ===

    for (int lat = 0; lat <= latSegments; ++lat)
    {
        const float v = static_cast<float>(lat) / latSegments;
        const float theta = v * (M_PI / 2.0f);

        const float sinTheta = sin(theta);
        const float cosTheta = cos(theta);

        for (int lon = 0; lon <= lonSegments; ++lon)
        {
            const float u = static_cast<float>(lon) / lonSegments;
            const float phi = u * 2.0f * M_PI;

            const float sinPhi = sin(phi);
            const float cosPhi = cos(phi);

            const glm::vec3 normal(cosTheta * cosPhi, sinTheta, cosTheta * sinPhi);

            const glm::vec3 position = glm::vec3(0.0f, halfCylinderHeight, 0.0f) + normal * radius;

            const glm::vec2 uv(u, v / 2.0f);

            geometry.vertices.push_back({position, normal, uv});
        }
    }

    // === Generate Indices ===

    int offset = 0;

    // Bottom Hemisphere

    for (int lat = 0; lat < latSegments; ++lat)
    {
        for (int lon = 0; lon < lonSegments; ++lon)
        {
            const int current = offset + lat * vertexCountPerCircle + lon;

            const int next = current + vertexCountPerCircle;

            geometry.indices.push_back(current);
            geometry.indices.push_back(next);
            geometry.indices.push_back(current + 1);

            geometry.indices.push_back(next);
            geometry.indices.push_back(next + 1);
            geometry.indices.push_back(current + 1);
        }
    }

    offset += (latSegments + 1) * vertexCountPerCircle;

    // Cylinder Body

    for (int lon = 0; lon < lonSegments; ++lon)
    {
        const int current = offset + lon;
        const int next = current + vertexCountPerCircle;

        geometry.indices.push_back(current);
        geometry.indices.push_back(next);
        geometry.indices.push_back(current + 1);

        geometry.indices.push_back(next);
        geometry.indices.push_back(next + 1);
        geometry.indices.push_back(current + 1);
    }

    offset += 2 * vertexCountPerCircle;

    // Top Hemisphere

    for (int lat = 0; lat < latSegments; ++lat)
    {
        for (int lon = 0; lon < lonSegments; ++lon)
        {
            const int current = offset + lat * vertexCountPerCircle + lon;

            const int next = current + vertexCountPerCircle;

            geometry.indices.push_back(current);
            geometry.indices.push_back(next);
            geometry.indices.push_back(current + 1);

            geometry.indices.push_back(next);
            geometry.indices.push_back(next + 1);
            geometry.indices.push_back(current + 1);
        }
    }
}

// FIXME: 
void MeshFactory::SetCylinderMesh(MeshGeometry& geometry, const int segments, const float radius, const float height)
{
    float halfHeight = height / 2.0f;
    float angleStep = (2.0f * M_PI) / segments;

    // Generate vertices and indices for the top and bottom circles
    int baseIndex = 0;

    // Top center vertex
    geometry.vertices.push_back({{0.0f, halfHeight, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.5f}});
    baseIndex++;

    // Top circle
    for (int i = 0; i < segments; i++)
    {
        float x = radius * cos(i * angleStep);
        float z = radius * sin(i * angleStep);
        float u = (x / radius + 1.0f) / 2.0f;
        float v = (z / radius + 1.0f) / 2.0f;

        geometry.vertices.push_back({{x, halfHeight, z}, {0.0f, 1.0f, 0.0f}, {u, v}});
    }

    // Bottom center vertex
    geometry.vertices.push_back({{0.0f, -halfHeight, 0.0f}, {0.0f, -1.0f, 0.0f}, {0.5f, 0.5f}});
    baseIndex++;

    // Bottom circle
    for (int i = 0; i < segments; i++)
    {
        float x = radius * cos(i * angleStep);
        float z = radius * sin(i * angleStep);
        float u = (x / radius + 1.0f) / 2.0f;
        float v = (z / radius + 1.0f) / 2.0f;

        geometry.vertices.push_back({{x, -halfHeight, z}, {0.0f, -1.0f, 0.0f}, {u, v}});
    }

    // Indices for top cap
    for (int i = 1; i <= segments; i++)
    {
        int next = (i % segments) + 1;
        geometry.indices.push_back(0);     // Center vertex
        geometry.indices.push_back(i);     // Current segment vertex
        geometry.indices.push_back(next);  // Next segment vertex
    }

    // Indices for bottom cap
    int bottomCenterIndex = segments + 1;
    int bottomStartIndex = segments + 2;
    for (int i = 0; i < segments; i++)
    {
        int current = bottomStartIndex + i;
        int next = bottomStartIndex + ((i + 1) % segments);
        geometry.indices.push_back(bottomCenterIndex);  // Center vertex
        geometry.indices.push_back(next);               // Next segment vertex
        geometry.indices.push_back(current);            // Current segment vertex
    }

    // Side vertices and indices
    for (int i = 0; i < segments; i++)
    {
        int currentTop = 1 + i;
        int nextTop = 1 + ((i + 1) % segments);
        int currentBottom = bottomStartIndex + i;
        int nextBottom = bottomStartIndex + ((i + 1) % segments);

        // First triangle (current top, next top, current bottom)
        geometry.indices.push_back(currentTop);
        geometry.indices.push_back(nextTop);
        geometry.indices.push_back(currentBottom);

        // Second triangle (current bottom, next top, next bottom)
        geometry.indices.push_back(currentBottom);
        geometry.indices.push_back(nextTop);
        geometry.indices.push_back(nextBottom);
    }
}

void MeshFactory::SetPlaneMesh(MeshGeometry& geometry)
{
    geometry.indices = {
        0, 1, 2, 2, 3, 0  // Two triangles making the plane (quad)
    };

    geometry.vertices = {
        // Bottom-left
        {{-0.5f, 0.0f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},  // Position, normal, UV
        // Bottom-right
        {{0.5f, 0.0f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},  // Position, normal, UV
        // Top-right
        {{0.5f, 0.0f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},  // Position, normal, UV
        // Top-left
        {{-0.5f, 0.0f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}}  // Position, normal, UV
    };
}

void MeshFactory::SetWireCubeMesh(MeshGeometry& geometry)
{
    geometry.vertices = {
        // Back face
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},  // Bottom-left-back
        {{0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},   // Bottom-right-back
        {{0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},    // Top-right-back
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},   // Top-left-back

        // Front face
        {{-0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},  // Bottom-left-front
        {{0.5f, -0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},   // Bottom-right-front
        {{0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},    // Top-right-front
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},   // Top-left-front

        // Left face
        {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},  // Bottom-left-back
        {{-0.5f, 0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},   // Top-left-back
        {{-0.5f, 0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},    // Top-left-front
        {{-0.5f, -0.5f, 0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},   // Bottom-left-front

        // Right face
        {{0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},  // Bottom-right-back
        {{0.5f, 0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},   // Top-right-back
        {{0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},    // Top-right-front
        {{0.5f, -0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},   // Bottom-right-front

        // Bottom face
        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},  // Bottom-left-back
        {{0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},   // Bottom-right-back
        {{0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},    // Bottom-right-front
        {{-0.5f, -0.5f, 0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},   // Bottom-left-front

        // Top face
        {{-0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},  // Top-left-back
        {{0.5f, 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},   // Top-right-back
        {{0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},    // Top-right-front
        {{-0.5f, 0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}}    // Top-left-front
    };

    geometry.indices = {
        0, 1, 
        1, 2, 
        2, 3, 
        3, 0,

        4, 5, 
        5, 6, 
        6, 7, 
        7, 4,

        0, 4,
        1, 5,
        2, 6, 
        3, 7
    };
}
