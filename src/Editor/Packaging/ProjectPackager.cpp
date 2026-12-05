#include "ProjectPackager.h"

#include <algorithm>
#include <chrono>
#include <limits>
#include <system_error>

#include "DefaultAssetCollector.h"
#include "ProjectAssetExtractor.h"
#include "AssetDependencyValidator.h"

#include "../AssetManagement/EditorAssetRegistry.h"
#include "../AssetManagement/ProjectAssetScanner.h"

#include "../../Core/IO/Packaging/AssetPackReader.h"

using namespace DreamEngine::Editor::Packaging;
using namespace DreamEngine::Editor::AssetManagement;
using namespace DreamEngine::Core::IO::Packaging;

namespace
{

class TemporaryPackageGuard final
{
   public:
    explicit TemporaryPackageGuard(const std::filesystem::path& path) : m_path(path) {}

    ~TemporaryPackageGuard()
    {
        if (!m_active)
            return;

        std::error_code error;

        std::filesystem::remove(m_path, error);
    }

    TemporaryPackageGuard(const TemporaryPackageGuard&) = delete;

    TemporaryPackageGuard& operator=(const TemporaryPackageGuard&) = delete;

    void Release() noexcept { m_active = false; }

   private:
    std::filesystem::path m_path;
    bool m_active = true;
};

}  // namespace

ProjectPackagingResult ProjectPackager::Package(const ProjectConfiguration& configuration, const std::filesystem::path& defaultAssetsPath, const std::filesystem::path& outputPath)
{
    using Clock = std::chrono::steady_clock;

    const auto startTime = Clock::now();

    ProjectPackagingResult result;

    result.outputPath = outputPath;

    const auto finish = [&]()
    {
        result.elapsedSeconds = std::chrono::duration<double>(Clock::now() - startTime).count();

        return result;
    };

    const auto fail = [&](const std::string& error)
    {
        result.success = false;
        result.error = error;

        return finish();
    };

    try
    {
        // 1. Validate output path.

        if (outputPath.empty() || outputPath.filename().empty() || outputPath.extension() != ".pak")
        {
            return fail("Invalid package output path");
        }

        const auto finalPath = std::filesystem::absolute(outputPath).lexically_normal();

        result.outputPath = finalPath;

        auto temporaryPath = finalPath;
        temporaryPath += ".tmp";

        // 2. Discover project assets.

        EditorAssetRegistry registry;
        ProjectAssetScanner scanner;

        if (!scanner.Scan(configuration, registry))
            return fail(scanner.GetLastError());

        // 3. Collect default assets.

        DefaultAssetCollector defaultCollector;

        std::vector<PackagedAsset> defaultAssets;

        if (!defaultCollector.Collect(defaultAssetsPath, defaultAssets))
        {
            return fail(defaultCollector.GetLastError());
        }

        // 4. Initialize dependency validation.

        AssetDependencyValidator validator;

        if (!validator.Initialize(registry, defaultAssets))
        {
            return fail(validator.GetLastError());
        }

        // 5. Validate default dependencies.

        for (const auto& asset : defaultAssets)
        {
            if (!validator.Validate(asset))
                return fail(validator.GetLastError());
        }

        // 6. Prepare output directory.

        std::filesystem::create_directories(finalPath.parent_path());

        // 7. Do not overwrite an existing temporary file.

        if (std::filesystem::exists(temporaryPath))
        {
            return fail("Temporary package already exists: " + temporaryPath.string());
        }

        TemporaryPackageGuard temporaryGuard(temporaryPath);

        AssetPackWriter writer;

        if (!writer.Open(temporaryPath))
        {
            return fail("Could not open temporary package: " + temporaryPath.string());
        }

        // 8. Write default assets.

        for (const auto& asset : defaultAssets)
        {
            if (!WriteAsset(writer, asset, result))
            {
                writer.Abort();

                return finish();
            }

            ++result.defaultAssetCount;
        }

        // Release default payload memory.

        defaultAssets.clear();

        // 9. Obtain project asset keys.

        auto keys = registry.GetAssets();

        std::sort(keys.begin(), keys.end(),
                  [](const ResourceKey& left, const ResourceKey& right)
                  {
                      if (left.type != right.type)
                          return left.type < right.type;

                      return left.resourceId < right.resourceId;
                  });

        // 10. Extract and write project assets.

        ProjectAssetExtractor extractor;

        for (const auto& key : keys)
        {
            const auto* entry = registry.Find(key);

            if (entry == nullptr)
            {
                writer.Abort();

                return fail("Could not find registered asset: " + key.resourceId);
            }

            PackagedAsset asset;

            if (!extractor.Extract(*entry, configuration, asset))
            {
                writer.Abort();

                return fail(extractor.GetLastError());
            }

            if (!(asset.key == key))
            {
                writer.Abort();

                return fail("Extracted asset key mismatch: " + key.resourceId);
            }

            if (!validator.Validate(asset))
            {
                writer.Abort();

                return fail(validator.GetLastError());
            }

            if (!WriteAsset(writer, asset, result))
            {
                writer.Abort();

                return finish();
            }

            ++result.projectAssetCount;
        }

        // 11. Finalize the temporary package.

        if (!writer.Finalize())
        {
            writer.Abort();

            return fail("Could not finalize asset package");
        }

        // 12. Verify generated package.

        const auto expectedAssetCount = result.defaultAssetCount + result.projectAssetCount;

        std::string verificationError;

        if (!VerifyPackage(temporaryPath, expectedAssetCount, verificationError))
        {
            return fail(verificationError);
        }

        result.packageSize = std::filesystem::file_size(temporaryPath);

        // 13. Publish the completed package.

        std::string publicationError;

        if (!PublishPackage(temporaryPath, finalPath, publicationError))
        {
            return fail(publicationError);
        }

        temporaryGuard.Release();

        result.success = true;

        return finish();
    }
    catch (const std::exception& exception)
    {
        return fail(exception.what());
    }
}

bool ProjectPackager::WriteAsset(AssetPackWriter& writer, const PackagedAsset& asset, ProjectPackagingResult& result)
{
    const auto payloadSize = static_cast<uint64_t>(asset.payload.size());

    if (payloadSize > std::numeric_limits<uint64_t>::max() - result.payloadSize)
    {
        result.error = "Package payload size overflow";

        return false;
    }

    if (!writer.Add(asset.key.type, asset.key.resourceId, asset.version, asset.payload))
    {
        result.error = "Could not write asset: " + asset.key.resourceId;

        return false;
    }

    result.payloadSize += payloadSize;

    return true;
}

bool ProjectPackager::VerifyPackage(const std::filesystem::path& packagePath, std::size_t expectedAssetCount, std::string& error)
{
    AssetPackReader reader;

    if (!reader.Open(packagePath))
    {
        error = "Could not reopen generated package: " + packagePath.string();

        return false;
    }

    const auto actualAssetCount = reader.GetHeader().entryCount;

    reader.Close();

    if (actualAssetCount != expectedAssetCount)
    {
        error =
            "Generated package asset count mismatch. "
            "Expected: " +
            std::to_string(expectedAssetCount) + ", actual: " + std::to_string(actualAssetCount);

        return false;
    }

    return true;
}

bool ProjectPackager::PublishPackage(const std::filesystem::path& temporaryPath, const std::filesystem::path& outputPath, std::string& error)
{
    std::error_code filesystemError;

    std::filesystem::rename(temporaryPath, outputPath, filesystemError);

    if (filesystemError)
    {
        error = "Could not publish package: " + outputPath.string() + ". Reason: " + filesystemError.message();

        return false;
    }

    return true;
}