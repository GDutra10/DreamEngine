#ifndef EDITOR_PACKAGING_PACKAGED_ASSET_H_
#define EDITOR_PACKAGING_PACKAGED_ASSET_H_

#include <cstdint>
#include <vector>

#include "../../Core/IO/Packaging/ResourceKey.h"

namespace DreamEngine::Editor::Packaging
{

using namespace DreamEngine::Core::IO::Packaging;

struct PackagedAsset
{
    ResourceKey key;
    uint32_t version = 0;
    std::vector<uint8_t> payload;
    std::vector<ResourceKey> dependencies;
};

}  // namespace DreamEngine::Editor::Packaging
#endif