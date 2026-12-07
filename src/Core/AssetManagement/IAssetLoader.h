#ifndef CORE_ASSET_MANAGEMENT_I_ASSET_LOADER_H_
#define CORE_ASSET_MANAGEMENT_I_ASSET_LOADER_H_

#include "../IO/Packaging/ResourceKey.h"

namespace DreamEngine::Core::AssetManagement
{

using namespace DreamEngine::Core::IO::Packaging;

class IAssetLoader
{
   public:
    virtual ~IAssetLoader() = default;
    virtual bool Load(const ResourceKey& key) = 0;
};

}  // namespace DreamEngine::Core::AssetManagement
#endif