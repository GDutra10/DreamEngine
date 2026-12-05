#include "MemoryBinaryInput.h"

#include <cstring>

using namespace DreamEngine::Core::IO::Streams;

bool MemoryBinaryInput::Open(std::span<const uint8_t> buffer)
{
    if (IsOpen())
        return false;

    m_buffer = buffer;

    m_position = 0;
    m_isOpen = true;

    return true;
}

bool MemoryBinaryInput::Read(std::span<uint8_t> buffer)
{
    if (!IsOpen())
        return false;

    if (buffer.empty())
        return true;

    if (m_position > m_buffer.size() || buffer.size() > m_buffer.size() - m_position)
        return false;

    std::memcpy(buffer.data(), m_buffer.data() + m_position, buffer.size());
    m_position += buffer.size();

    return true;
}

bool MemoryBinaryInput::Seek(uint64_t offset)
{
    if (!IsOpen())
        return false;

    if (offset > m_buffer.size())
        return false;

    m_position = offset;

    return true;
}

bool MemoryBinaryInput::GetPosition(uint64_t& position)
{
    if (!IsOpen())
        return false;

    position = m_position;

    return true;
}

uint64_t MemoryBinaryInput::GetSize() const noexcept
{
    return m_buffer.size();
}

bool MemoryBinaryInput::IsOpen() const noexcept
{
    return m_isOpen;
}

bool MemoryBinaryInput::Close()
{
    m_buffer = {};

    m_position = 0;
    m_isOpen = false;

    return true;
}