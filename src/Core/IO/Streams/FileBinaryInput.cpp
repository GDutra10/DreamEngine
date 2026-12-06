#include "FileBinaryInput.h"

#include <limits>

using namespace DreamEngine::Core::IO::Streams;

bool FileBinaryInput::Open(const std::filesystem::path& path)
{
    if (IsOpen())
        return false;

    m_size = 0;
    m_stream.clear();

    m_stream.open(path, std::ios::binary | std::ios::in | std::ios::ate);

    if (!IsOpen() || !m_stream.good())
    {
        Close();
        return false;
    }

    if (!GetPosition(m_size) || !Seek(0))
    {
        Close();
        return false;
    }

    return true;
}

bool FileBinaryInput::Read(std::span<uint8_t> buffer)
{
    if (!IsOpen() || !m_stream.good())
        return false;

    if (buffer.empty())
        return true;

    if (buffer.size() > static_cast<uint64_t>(std::numeric_limits<std::streamsize>::max()))
        return false;

    uint64_t position = 0;

    if (!GetPosition(position))
        return false;

    if (position > m_size || buffer.size() > m_size - position)
        return false;

    m_stream.read(reinterpret_cast<char*>(buffer.data()), static_cast<std::streamsize>(buffer.size()));

    return m_stream.good();
}

bool FileBinaryInput::Seek(uint64_t offset)
{
    if (!IsOpen())
        return false;

    if (offset > m_size)
        return false;

    if (offset > static_cast<uint64_t>(std::numeric_limits<std::streamoff>::max()))
        return false;

    m_stream.clear();
    m_stream.seekg(static_cast<std::streamoff>(offset), std::ios::beg);

    return m_stream.good();
}

bool FileBinaryInput::GetPosition(uint64_t& position)
{
    if (!IsOpen() || !m_stream.good())
        return false;

    const auto currentPosition = m_stream.tellg();

    if (currentPosition == std::streampos(-1))
        return false;

    const auto offset = static_cast<std::streamoff>(currentPosition);

    if (offset < 0)
        return false;

    position = static_cast<uint64_t>(offset);

    return true;
}

uint64_t FileBinaryInput::GetSize() const noexcept
{
    return m_size;
}

bool FileBinaryInput::IsOpen() const noexcept
{
    return m_stream.is_open();
}

bool FileBinaryInput::Close()
{
    m_size = 0;

    if (!IsOpen())
        return true;

    m_stream.clear();
    m_stream.close();

    return !m_stream.fail();
}