#ifndef CORE_IO_PACKAGING_ASSET_PACK_ENTRY_H_
#define CORE_IO_PACKAGING_ASSET_PACK_ENTRY_H_

#include <string>

#include "CoreExport.h"
#include "AssetType.h"

namespace DreamEngine::Core::IO::Packaging
{
struct CORE_API AssetPackEntry
{
    std::string resourceId;
    AssetType type = AssetType::Unknown;
    uint32_t version = 0;
    uint64_t offset = 0;
    uint64_t size = 0;
};
}  // namespace DreamEngine::Core::IO::Packaging
#endif