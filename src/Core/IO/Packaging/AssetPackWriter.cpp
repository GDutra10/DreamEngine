#include "AssetPackWriter.h"

#include <limits>
#include <system_error>
#include <utility>

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::IO::Packaging;

AssetPackWriter::~AssetPackWriter()
{
    Abort();
}

bool AssetPackWriter::Open(const std::filesystem::path& path)
{
    if (IsOpen())
        return false;

    Reset();

    m_path = path;

    if (!m_writer.Open(path))
    {
        Reset();

        return false;
    }

    if (!WriteHeader())
    {
        Abort();

        return false;
    }

    return true;
}

bool AssetPackWriter::Add(AssetType type, const std::string& resourceId, uint32_t version, std::span<const uint8_t> data)
{
    if (!IsOpen())
        return false;

    if (type == AssetType::Unknown || resourceId.empty() || version == 0)
        return false;

    if (resourceId.size() > std::numeric_limits<uint32_t>::max())
        return false;

    if (m_entries.size() >= std::numeric_limits<uint32_t>::max())
        return false;

    ResourceKey key{type, resourceId};

    if (m_keys.contains(key))
        return false;

    uint64_t offset = 0;

    if (!m_writer.GetPosition(offset))
    {
        Abort();
        return false;
    }

    AssetPackEntry entry;
    entry.resourceId = resourceId;
    entry.type = type;
    entry.version = version;
    entry.offset = offset;
    entry.size = static_cast<uint64_t>(data.size());

    if (!m_writer.WriteBytes(data))
    {
        Abort();
        return false;
    }

    m_entries.push_back(std::move(entry));
    m_keys.insert(std::move(key));

    return true;
}

bool AssetPackWriter::WriteHeader()
{
    return m_writer.WriteUInt32(m_header.magic) &&
        m_writer.WriteUInt32(m_header.version) &&
        m_writer.WriteUInt32(m_header.headerSize) &&
        m_writer.WriteUInt32(m_header.entryCount) &&
        m_writer.WriteUInt64(m_header.indexOffset) &&
        m_writer.WriteUInt64(m_header.indexSize);
}

bool AssetPackWriter::WriteEntry(const AssetPackEntry& entry)
{
    return m_writer.WriteString(entry.resourceId) &&
        m_writer.WriteUInt32(static_cast<uint32_t>(entry.type)) &&
        m_writer.WriteUInt32(entry.version) &&
        m_writer.WriteUInt64(entry.offset) &&
        m_writer.WriteUInt64(entry.size);
}

bool AssetPackWriter::WriteIndex()
{
    for (const auto& entry : m_entries)
    {
        if (!WriteEntry(entry))
            return false;
    }

    return true;
}

bool AssetPackWriter::Finalize()
{
    if (!IsOpen())
        return false;

    m_header.entryCount = static_cast<uint32_t>(m_entries.size());

    if (!m_writer.GetPosition(m_header.indexOffset))
    {
        Abort();
        return false;
    }

    if (!WriteIndex())
    {
        Abort();
        return false;
    }

    uint64_t endPosition = 0;

    if (!m_writer.GetPosition(endPosition))
    {
        Abort();
        return false;
    }

    m_header.indexSize = endPosition - m_header.indexOffset;

    if (!m_writer.Seek(0) || !WriteHeader())
    {
        Abort();
        return false;
    }

    if (!m_writer.Close())
    {
        Abort();
        return false;
    }

    Reset();

    return true;
}

void AssetPackWriter::Abort()
{
    if (m_writer.IsOpen())
        m_writer.Close();

    if (!m_path.empty())
    {
        std::error_code error;
        std::filesystem::remove(m_path, error);
    }

    Reset();
}

void AssetPackWriter::Reset()
{
    m_header = AssetPackHeader{};
    m_entries.clear();
    m_keys.clear();
    m_path.clear();
}

bool AssetPackWriter::IsOpen() const noexcept
{
    return m_writer.IsOpen();
}
