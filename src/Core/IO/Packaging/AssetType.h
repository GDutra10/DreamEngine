#ifndef CORE_IO_PACKAGING_ASSET_TYPE_H_
#define CORE_IO_PACKAGING_ASSET_TYPE_H_

#include "CoreExport.h"

namespace DreamEngine::Core::IO::Packaging
{
enum class CORE_API AssetType : uint32_t
{
   Unknown = 0,
   Mesh = 1,
   Texture = 2,
   Material = 3,
   Shader = 4,
   Audio = 5,
   Font = 6,
   UI = 7,
   Prefab = 8,
   Scene = 9,
   GameConfiguration = 10
};
}  // namespace DreamEngine::Core::IO
#endif