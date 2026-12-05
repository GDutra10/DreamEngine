#include "MemoryBinaryOutput.h"

#include <cstring>
#include <utility>

using namespace DreamEngine::Core::IO::Streams;

bool MemoryBinaryOutput::Open()
{
    if (IsOpen())
        return false;

    m_buffer.clear();
    m_position = 0;
    m_isOpen = true;

    return true;
}

bool MemoryBinaryOutput::Write(std::span<const uint8_t> data)
{
    if (!IsOpen())
        return false;

    if (data.empty())
        return true;

    if (m_position > m_buffer.max_size() || data.size() > m_buffer.max_size() - m_position)
        return false;

    const auto endPosition = m_position + data.size();

    if (endPosition > m_buffer.size())
        m_buffer.resize(static_cast<std::size_t>(endPosition));

    std::memcpy(m_buffer.data() + m_position, data.data(), data.size());

    m_position = endPosition;

    return true;
}

bool MemoryBinaryOutput::Seek(uint64_t offset)
{
    if (!IsOpen())
        return false;

    if (offset > m_buffer.size())
        return false;

    m_position = offset;

    return true;
}

bool MemoryBinaryOutput::GetPosition(uint64_t& position)
{
    if (!IsOpen())
        return false;

    position = m_position;

    return true;
}

bool MemoryBinaryOutput::IsOpen() const noexcept
{
    return m_isOpen;
}

bool MemoryBinaryOutput::Close()
{
    m_buffer.clear();

    m_position = 0;
    m_isOpen = false;

    return true;
}

const std::vector<uint8_t>& MemoryBinaryOutput::GetBuffer() const noexcept
{
    return m_buffer;
}

bool MemoryBinaryOutput::TakeBuffer(std::vector<uint8_t>& buffer)
{
    if (!IsOpen())
        return false;

    buffer = std::move(m_buffer);

    Close();

    return true;
}