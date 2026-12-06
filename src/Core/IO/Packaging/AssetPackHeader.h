#ifndef CORE_IO_PACKAGING_ASSET_PACK_HEADER_H_
#define CORE_IO_PACKAGING_ASSET_PACK_HEADER_H_

#include <string>

#include "CoreExport.h"
#include "EngineDefine.h"

namespace DreamEngine::Core::IO::Packaging
{
struct CORE_API AssetPackHeader
{
    uint32_t magic = DEPK_MAGIC;
    uint32_t version = DEPK_VERSION;
    uint32_t headerSize = DEPK_HEADER_SIZE;
    uint32_t entryCount = 0;
    uint64_t indexOffset = 0;
    uint64_t indexSize = 0;
};
}  // namespace DreamEngine::Core::IO::Packaging
#endif