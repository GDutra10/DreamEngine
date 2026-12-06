#ifndef EDITOR_PACKAGING_PROJECT_PACKAGING_RESULT_H_
#define EDITOR_PACKAGING_PROJECT_PACKAGING_RESULT_H_

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>

namespace DreamEngine::Editor::Packaging
{

struct ProjectPackagingResult
{
    bool success = false;

    std::string error;

    std::filesystem::path outputPath;

    std::size_t defaultAssetCount = 0;
    std::size_t projectAssetCount = 0;

    uint64_t payloadSize = 0;
    uint64_t packageSize = 0;

    double elapsedSeconds = 0.0;

    std::size_t generatedAssetCount = 0;

    std::size_t GetTotalAssetCount() const noexcept { return defaultAssetCount + projectAssetCount + generatedAssetCount; }
};

}  // namespace DreamEngine::Editor::Packaging
#endif