#include "FileBinaryOutput.h"

#include <limits>

using namespace DreamEngine::Core::IO::Streams;

bool FileBinaryOutput::Open(const std::filesystem::path& path)
{
    if (IsOpen())
        return false;

    m_stream.clear();
    m_stream.open(path, std::ios::binary | std::ios::out | std::ios::trunc);

    return m_stream.is_open() && m_stream.good();
}

bool FileBinaryOutput::Write(std::span<const uint8_t> data)
{
    if (!IsOpen() || !m_stream.good())
        return false;

    if (data.empty())
        return true;

    if (data.size() > static_cast<uint64_t>(std::numeric_limits<std::streamsize>::max()))
    {
        return false;
    }

    m_stream.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));

    return m_stream.good();
}

bool FileBinaryOutput::Seek(uint64_t offset)
{
    if (!IsOpen() || !m_stream.good())
        return false;

    if (offset > static_cast<uint64_t>(std::numeric_limits<std::streamoff>::max()))
    {
        return false;
    }

    m_stream.seekp(static_cast<std::streamoff>(offset), std::ios::beg);

    return m_stream.good();
}

bool FileBinaryOutput::GetPosition(uint64_t& position)
{
    if (!IsOpen() || !m_stream.good())
        return false;

    const auto currentPosition = m_stream.tellp();

    if (currentPosition == std::streampos(-1))
        return false;

    const auto offset = static_cast<std::streamoff>(currentPosition);

    if (offset < 0)
        return false;

    position = static_cast<uint64_t>(offset);

    return true;
}

bool FileBinaryOutput::IsOpen() const noexcept
{
    return m_stream.is_open();
}

bool FileBinaryOutput::Close()
{
    if (!IsOpen())
        return true;

    m_stream.close();

    return !m_stream.fail();
}