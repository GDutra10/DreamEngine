#ifndef CORE_IO_PACKAGING_RESOURCE_KEY_HASH_H_
#define CORE_IO_PACKAGING_RESOURCE_KEY_HASH_H_

#include <string>

#include "AssetType.h"
#include "CoreExport.h"
#include "ResourceKey.h"

namespace DreamEngine::Core::IO::Packaging
{
struct CORE_API ResourceKeyHash
{
    std::size_t operator()(const ResourceKey& key) const noexcept
    {
        const auto typeHash = std::hash<AssetType>{}(key.type);

        const auto resourceIdHash = std::hash<std::string>{}(key.resourceId);

        return typeHash ^ (resourceIdHash + 0x9e3779b9u + (typeHash << 6) + (typeHash >> 2));
    }
};
}  // namespace DreamEngine::Core::IO::Packaging
#endif