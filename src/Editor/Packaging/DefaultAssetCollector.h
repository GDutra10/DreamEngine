#ifndef EDITOR_PACKAGING_DEFAULT_ASSET_COLLECTOR_H_
#define EDITOR_PACKAGING_DEFAULT_ASSET_COLLECTOR_H_

#include <filesystem>
#include <string>
#include <vector>

#include "PackagedAsset.h"

#include "../../Core/Render/Factories/MeshFactory.h"

namespace DreamEngine::Editor::Packaging
{

using namespace DreamEngine::Core::Render;

class DefaultAssetCollector final
{
   public:
    bool Collect(const std::filesystem::path& assetsPath, std::vector<PackagedAsset>& assets);

    const std::string& GetLastError() const noexcept;

   private:
    std::string m_lastError;

    bool CollectShader(const std::filesystem::path& assetsPath, std::vector<PackagedAsset>& assets);

    bool CollectMaterial(std::vector<PackagedAsset>& assets);

    bool CollectTexture(const std::filesystem::path& assetsPath, std::vector<PackagedAsset>& assets);

    bool CollectFont(const std::filesystem::path& assetsPath, std::vector<PackagedAsset>& assets);

    bool CollectMeshes(std::vector<PackagedAsset>& assets);

    bool CollectMesh(const std::string& resourceId, Shape shape, std::vector<PackagedAsset>& assets);

    bool Fail(const std::string& message);
};

}  // namespace DreamEngine::Editor::Packaging
#endif