#ifndef CORE_RENDER_FACTORIES_MESH_FACTORIES_H_
#define CORE_RENDER_FACTORIES_MESH_FACTORIES_H_

#include "../Mesh.h"
#include "../Shape.h"
#include "../PrimitiveTopology.h"
#include "../MeshGeometry.h"

#include "CoreExport.h"

namespace DreamEngine::Core::Render::Factories
{
    using namespace DreamEngine::Core::Render;

class CORE_API MeshFactory
    {
public:
   static Mesh* CreateMesh(Shape shape, PrimitiveTopology topology = PrimitiveTopology::Triangles);
   static bool GenerateGeometry(Shape shape, MeshGeometry& geometry);

   private:
    static Mesh* GetMesh();
    static void SetCubeMesh(MeshGeometry& geometry);
    static void SetSphereMesh(MeshGeometry& geometry, int latitudeSegments = 16, int longitudeSegments = 32);
    static void SetCapsuleMesh(MeshGeometry& geometry, float radius, float height, int segments);
    static void SetCylinderMesh(MeshGeometry& geometry, int segments = 32, float radius = 0.5f, float height = 1.0f);
    static void SetPlaneMesh(MeshGeometry& geometry);
    static void SetWireCubeMesh(MeshGeometry& geometry);
    };
}  // namespace DreamEngine::Core::Render
#endif