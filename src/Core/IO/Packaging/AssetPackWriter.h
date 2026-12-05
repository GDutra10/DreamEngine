#ifndef CORE_IO_PACKAGING_ASSET_PACK_WRITER_H_
#define CORE_IO_PACKAGING_ASSET_PACK_WRITER_H_

#include <filesystem>
#include <span>
#include <string>
#include <unordered_set>
#include <vector>

#include "../../CoreExport.h"
#include "../BinaryWriter.h"
#include "AssetPackHeader.h"
#include "AssetPackEntry.h"
#include "ResourceKey.h"
#include "ResourceKeyHash.h"

namespace DreamEngine::Core::IO::Packaging
{
class CORE_API AssetPackWriter final
{
   public:
    AssetPackWriter() = default;
    ~AssetPackWriter();

    AssetPackWriter(const AssetPackWriter&) = delete;
    AssetPackWriter& operator=(const AssetPackWriter&) = delete;

    bool Open(const std::filesystem::path& path);
    bool Add(AssetType type, const std::string& resourceId, uint32_t version, std::span<const uint8_t> data);
    bool Finalize();
    void Abort();
    bool IsOpen() const noexcept;

   private:
    bool WriteHeader();
    bool WriteIndex();
    bool WriteEntry(const AssetPackEntry& entry);

    void Reset();

   private:
    BinaryWriter m_writer;

    AssetPackHeader m_header;
    std::vector<AssetPackEntry> m_entries;
    std::unordered_set<ResourceKey, ResourceKeyHash> m_keys;
    std::filesystem::path m_path;
};
}  // namespace DreamEngine::Core::IO::Packaging
#endif