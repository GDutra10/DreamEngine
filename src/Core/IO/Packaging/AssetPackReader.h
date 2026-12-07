#ifndef CORE_IO_PACKAGING_ASSET_PACK_READER_H_
#define CORE_IO_PACKAGING_ASSET_PACK_READER_H_

#include <cstdint>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>
#include <cstddef>

#include "../BinaryReader.h"
#include "AssetPackEntry.h"
#include "AssetPackHeader.h"
#include "ResourceKey.h"
#include "ResourceKeyHash.h"

#include "../../CoreExport.h"

namespace DreamEngine::Core::IO::Packaging
{

class CORE_API AssetPackReader final
{
   public:
    AssetPackReader() = default;
    ~AssetPackReader() = default;

    AssetPackReader(const AssetPackReader&) = delete;
    AssetPackReader& operator=(const AssetPackReader&) = delete;

    bool Open(const std::filesystem::path& path);
    void Close();
    bool IsOpen() const noexcept;
    bool Contains(AssetType type, const std::string& resourceId) const;
    const AssetPackEntry* Find(AssetType type, const std::string& resourceId) const;
    bool Read(AssetType type, const std::string& resourceId, std::vector<uint8_t>& buffer);
    const AssetPackHeader& GetHeader() const noexcept;

    std::vector<ResourceKey> GetAssets() const;
    std::vector<ResourceKey> GetAssets(AssetType type) const;
    std::size_t GetCount() const noexcept;

   private:
    bool ReadHeader();
    bool ReadIndex();
    bool ReadEntry(AssetPackEntry& entry);

    bool ValidateHeader() const;
    bool ValidateEntry(const AssetPackEntry& entry) const;

   private:
    BinaryReader m_reader;
    AssetPackHeader m_header;
    std::unordered_map<ResourceKey, AssetPackEntry, ResourceKeyHash> m_entries;
};
}  // namespace DreamEngine::Core::IO::Packaging
#endif