#include "AssetPackReader.h"

#include <limits>
#include <utility>

using namespace DreamEngine::Core::IO::Packaging;

bool AssetPackReader::Open(const std::filesystem::path& path)
{
    if (IsOpen())
        return false;

    if (!m_reader.Open(path))
        return false;

    if (!ReadHeader() || !ValidateHeader() || !ReadIndex())
    {
        Close();
        return false;
    }

    return true;
}

void AssetPackReader::Close()
{
    m_reader.Close();
    m_entries.clear();
    m_header = AssetPackHeader{};
}

bool AssetPackReader::IsOpen() const noexcept
{
    return m_reader.IsOpen();
}

bool AssetPackReader::ReadHeader()
{
    return m_reader.ReadUInt32(m_header.magic) &&
        m_reader.ReadUInt32(m_header.version) &&
        m_reader.ReadUInt32(m_header.headerSize) &&
        m_reader.ReadUInt32(m_header.entryCount) &&
        m_reader.ReadUInt64(m_header.indexOffset) &&
        m_reader.ReadUInt64(m_header.indexSize);
}

bool AssetPackReader::ValidateHeader() const
{
    const uint64_t fileSize = m_reader.GetSize();

    if (m_header.magic != DEPK_MAGIC)
        return false;

    if (m_header.version != DEPK_VERSION)
        return false;

    if (m_header.headerSize != DEPK_HEADER_SIZE)
        return false;

    if (m_header.headerSize > fileSize)
        return false;

    if (m_header.indexOffset < m_header.headerSize || m_header.indexOffset > fileSize)
        return false;

    if (m_header.indexSize != fileSize - m_header.indexOffset)
        return false;

    // 28 fixed bytes + at least one resource ID byte.
    constexpr uint64_t minEntrySize = 29;

    if (m_header.entryCount > m_header.indexSize / minEntrySize)
        return false;

    if (m_header.entryCount == 0 && m_header.indexSize != 0)
        return false;

    return true;
}

bool AssetPackReader::ReadEntry(AssetPackEntry& entry)
{
    uint64_t position = 0;

    if (!m_reader.GetPosition(position))
        return false;

    const uint64_t remaining = m_reader.GetSize() - position;

    if (remaining < DEPK_ENTRY_FIXED_SIZE)
        return false;

    const auto maxIdLength = static_cast<uint32_t>(std::min<uint64_t>(DEPK_MAX_RESOURCE_ID_LENGTH, remaining - DEPK_ENTRY_FIXED_SIZE));

    uint32_t type = 0;

    if (!m_reader.ReadString(entry.resourceId, maxIdLength) ||
        !m_reader.ReadUInt32(type) ||
        !m_reader.ReadUInt32(entry.version) ||
        !m_reader.ReadUInt64(entry.offset) ||
        !m_reader.ReadUInt64(entry.size))
        return false;

    entry.type = static_cast<AssetType>(type);

    return true;
}

bool AssetPackReader::ValidateEntry(const AssetPackEntry& entry) const
{
    if (entry.resourceId.empty())
        return false;

    if (entry.version == 0)
        return false;

    if (entry.type == AssetType::Unknown)
        return false;

    if (entry.offset < m_header.headerSize || entry.offset > m_header.indexOffset)
        return false;

    if (entry.size > m_header.indexOffset - entry.offset)
        return false;

    return true;
}

bool AssetPackReader::ReadIndex()
{
    if (!m_reader.Seek(m_header.indexOffset))
        return false;

    for (uint32_t i = 0; i < m_header.entryCount; ++i)
    {
        AssetPackEntry entry;

        if (!ReadEntry(entry))
            return false;

        if (!ValidateEntry(entry))
            return false;

        ResourceKey key{entry.type, entry.resourceId};

        const bool inserted = m_entries.emplace(std::move(key), std::move(entry)).second;

        if (!inserted)
            return false;
    }

    uint64_t position = 0;

    if (!m_reader.GetPosition(position))
        return false;

    return position == m_reader.GetSize();
}

const AssetPackEntry* AssetPackReader::Find(AssetType type, const std::string& resourceId) const
{
    if (!IsOpen())
        return nullptr;

    const auto it = m_entries.find({type, resourceId});

    if (it == m_entries.end())
        return nullptr;

    return &it->second;
}

bool AssetPackReader::Contains(AssetType type, const std::string& resourceId) const
{
    return Find(type, resourceId) != nullptr;
}

const AssetPackHeader& AssetPackReader::GetHeader() const noexcept
{
    return m_header;
}

std::vector<ResourceKey> AssetPackReader::GetAssets() const
{
    std::vector<ResourceKey> assets;
    assets.reserve(m_entries.size());

    for (const auto& [key, entry] : m_entries)
        assets.push_back(key);

    return assets;
}

std::vector<ResourceKey> AssetPackReader::GetAssets(AssetType type) const
{
    std::vector<ResourceKey> assets;

    for (const auto& [key, entry] : m_entries)
    {
        if (key.type == type)
            assets.push_back(key);
    }

    return assets;
}

std::size_t AssetPackReader::GetCount() const noexcept
{
    return m_entries.size();
}

bool AssetPackReader::Read(AssetType type, const std::string& resourceId, std::vector<uint8_t>& buffer)
{
    const auto* entry = Find(type, resourceId);

    if (entry == nullptr)
        return false;

    std::vector<uint8_t> result;

    if (entry->size > result.max_size() || entry->size > std::numeric_limits<std::streamsize>::max())
        return false;

    if (!m_reader.Seek(entry->offset))
        return false;

    result.resize(static_cast<std::size_t>(entry->size));

    if (!m_reader.ReadBytes(result))
        return false;

    buffer = std::move(result);

    return true;
}
