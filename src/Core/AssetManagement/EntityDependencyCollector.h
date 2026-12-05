#ifndef CORE_ASSET_MANAGEMENT_ENTITY_DEPENDENCY_COLLECTOR_H_
#define CORE_ASSET_MANAGEMENT_ENTITY_DEPENDENCY_COLLECTOR_H_

#include <vector>

#include "../CoreExport.h"
#include "../IO/Packaging/ResourceKey.h"

#include "../GameSystem/Definitions/EntityDefinition.h"
#include "../GameSystem/Definitions/PrefabEntityDefinition.h"
#include "../GameSystem/Definitions/SceneDefinition.h"

namespace DreamEngine::Core::AssetManagement
{

using namespace DreamEngine::Core::IO::Packaging;
using namespace DreamEngine::Core::GameSystem::Definitions;

class CORE_API EntityDependencyCollector final
{
   public:
    static void Collect(const EntityDefinition& definition, std::vector<ResourceKey>& dependencies);

    static void Collect(const PrefabEntityDefinition& definition, std::vector<ResourceKey>& dependencies);

    static void Collect(const SceneDefinition& definition, std::vector<ResourceKey>& dependencies);
};

}  // namespace DreamEngine::Core::AssetManagement
#endif