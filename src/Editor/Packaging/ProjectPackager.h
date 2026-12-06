#ifndef EDITOR_PACKAGING_PROJECT_PACKAGER_H_
#define EDITOR_PACKAGING_PROJECT_PACKAGER_H_

#include <filesystem>
#include <string>

#include "PackagedAsset.h"
#include "ProjectPackagingResult.h"

#include "../Models/ProjectConfiguration.h"

#include "../../Core/GameSystem/GameConfiguration.h"
#include "../../Core/IO/Packaging/AssetPackWriter.h"

namespace DreamEngine::Editor::Packaging
{

using namespace DreamEngine::Editor::Models;
using namespace DreamEngine::Core::GameSystem;
using namespace DreamEngine::Core::IO::Packaging;

class ProjectPackager final
{
   public:
    ProjectPackagingResult Package(
        const ProjectConfiguration& configuration,
        const std::filesystem::path& defaultAssetsPath,
        const std::filesystem::path& outputPath,
        const GameConfiguration* gameConfiguration = nullptr);

   private:
    static bool WriteAsset(AssetPackWriter& writer, const PackagedAsset& asset, ProjectPackagingResult& result);

    static bool VerifyPackage(const std::filesystem::path& packagePath, std::size_t expectedAssetCount, std::string& error);

    static bool PublishPackage(const std::filesystem::path& temporaryPath, const std::filesystem::path& outputPath, std::string& error);

    static bool CreateGameConfigurationAsset(const GameConfiguration& configuration, PackagedAsset& asset);

    static void LogPackagingResult(const ProjectPackagingResult& result) noexcept;
};

}  // namespace DreamEngine::Editor::Packaging
#endif