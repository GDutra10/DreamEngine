#ifndef CORE_ASSETS_SHADERS_SHADER_ASSET_DATA_H_
#define CORE_ASSETS_SHADERS_SHADER_ASSET_DATA_H_

#include <string>

namespace DreamEngine::Core::Assets::Shaders
{

struct ShaderAssetData
{
    std::string name;
    std::string vertexSource;
    std::string fragmentSource;
};

}  // namespace DreamEngine::Core::Assets::Shaders
#endif