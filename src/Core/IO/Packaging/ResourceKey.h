#ifndef CORE_IO_PACKAGING_RESOURCE_KEY_H_
#define CORE_IO_PACKAGING_RESOURCE_KEY_H_

#include <string>

#include "CoreExport.h"
#include "AssetType.h"

namespace DreamEngine::Core::IO::Packaging
{
struct CORE_API ResourceKey
{
    AssetType type = AssetType::Unknown;
    std::string resourceId;

    bool operator==(const ResourceKey& other) const { return type == other.type && resourceId == other.resourceId; }
};
}  // namespace DreamEngine::Core::IO::Packaging
#endif