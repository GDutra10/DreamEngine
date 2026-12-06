#ifndef CORE_ASSETS_CONFIGURATIONS_GAME_CONFIGURATION_ASSET_SERIALIZER_H_
#define CORE_ASSETS_CONFIGURATIONS_GAME_CONFIGURATION_ASSET_SERIALIZER_H_

#include <cstdint>
#include <span>
#include <vector>

#include "../../CoreExport.h"
#include "../../GameSystem/GameConfiguration.h"

namespace DreamEngine::Core::Assets::Configurations
{

using namespace DreamEngine::Core::GameSystem;

class CORE_API GameConfigurationAssetSerializer final
{
   public:
    static bool Serialize(const GameConfiguration& configuration, std::vector<uint8_t>& payload);

    static bool Deserialize(std::span<const uint8_t> payload, uint32_t version, GameConfiguration& configuration);

   private:
    static bool Validate(const GameConfiguration& configuration);
};

}  // namespace DreamEngine::Core::Assets::Configurations
#endif