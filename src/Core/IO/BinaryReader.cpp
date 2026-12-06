#include "BinaryReader.h"

#include <array>
#include <utility>
#include <bit>

#include "Streams/FileBinaryInput.h"
#include "Streams/MemoryBinaryInput.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::IO::Streams;

bool BinaryReader::Open(const std::filesystem::path& path)
{
    if (IsOpen())
        return false;

    auto input = std::make_unique<FileBinaryInput>();

    if (!input->Open(path))
        return false;

    return Open(std::move(input));
}

bool BinaryReader::OpenMemory(std::span<const uint8_t> buffer)
{
    if (IsOpen())
        return false;

    auto input = std::make_unique<MemoryBinaryInput>();

    if (!input->Open(buffer))
        return false;

    return Open(std::move(input));
}

bool BinaryReader::Open(std::unique_ptr<IBinaryInput> input)
{
    if (IsOpen() || !input || !input->IsOpen())
        return false;

    m_input = std::move(input);

    return true;
}

bool BinaryReader::Close()
{
    if (!m_input)
        return true;

    const bool result = m_input->Close();

    m_input.reset();

    return result;
}

bool BinaryReader::IsOpen() const noexcept
{
    return m_input && m_input->IsOpen();
}

bool BinaryReader::ReadBytes(std::span<uint8_t> buffer)
{
    if (!IsOpen())
        return false;

    return m_input->Read(buffer);
}

bool BinaryReader::ReadString(std::string& value, uint32_t maxLength)
{
    uint32_t length = 0;

    if (!ReadUInt32(length))
        return false;

    if (length > maxLength)
        return false;

    uint64_t position = 0;

    if (!GetPosition(position))
        return false;

    const uint64_t size = GetSize();

    if (position > size || length > size - position)
        return false;

    std::string result;

    if (length > result.max_size())
        return false;

    result.resize(length);

    if (!ReadBytes(std::span<uint8_t>(reinterpret_cast<uint8_t*>(result.data()), result.size())))
        return false;

    value = std::move(result);

    return true;
}

bool BinaryReader::ReadUInt8(uint8_t& value)
{
    uint8_t result = 0;

    if (!ReadBytes(std::span<uint8_t>(&result, 1)))
        return false;

    value = result;

    return true;
}

bool BinaryReader::ReadUInt16(uint16_t& value)
{
    std::array<uint8_t, 2> bytes{};

    if (!ReadBytes(bytes))
        return false;

    value = static_cast<uint16_t>(static_cast<uint32_t>(bytes[0]) | (static_cast<uint32_t>(bytes[1]) << 8));

    return true;
}

bool BinaryReader::ReadUInt32(uint32_t& value)
{
    std::array<uint8_t, 4> bytes{};

    if (!ReadBytes(bytes))
        return false;

    value = static_cast<uint32_t>(bytes[0]) | 
        (static_cast<uint32_t>(bytes[1]) << 8) | 
        (static_cast<uint32_t>(bytes[2]) << 16) | 
        (static_cast<uint32_t>(bytes[3]) << 24);

    return true;
}

bool BinaryReader::ReadUInt64(uint64_t& value)
{
    std::array<uint8_t, 8> bytes{};

    if (!ReadBytes(bytes))
        return false;

    value = static_cast<uint64_t>(bytes[0]) |
        (static_cast<uint64_t>(bytes[1]) << 8) |
        (static_cast<uint64_t>(bytes[2]) << 16) |
        (static_cast<uint64_t>(bytes[3]) << 24) |
        (static_cast<uint64_t>(bytes[4]) << 32) |
        (static_cast<uint64_t>(bytes[5]) << 40) |
        (static_cast<uint64_t>(bytes[6]) << 48) |
        (static_cast<uint64_t>(bytes[7]) << 56);

    return true;
}

bool BinaryReader::ReadInt32(int32_t& value)
{
    uint32_t bits = 0;

    if (!ReadUInt32(bits))
        return false;

    value = std::bit_cast<int32_t>(bits);

    return true;
}

bool BinaryReader::ReadFloat(float& value)
{
    static_assert(sizeof(float) == sizeof(uint32_t));
    static_assert(std::numeric_limits<float>::is_iec559);

    uint32_t bits = 0;

    if (!ReadUInt32(bits))
        return false;

    value = std::bit_cast<float>(bits);

    return true;
}

bool BinaryReader::ReadDouble(double& value)
{
    static_assert(sizeof(double) == sizeof(uint64_t));
    static_assert(std::numeric_limits<double>::is_iec559);

    uint64_t bits = 0;

    if (!ReadUInt64(bits))
        return false;

    value = std::bit_cast<double>(bits);

    return true;
}

bool BinaryReader::ReadBool(bool& value)
{
    uint8_t result = 0;

    if (!ReadUInt8(result))
        return false;

    if (result > 1)
        return false;

    value = result == 1;

    return true;
}

bool BinaryReader::Seek(uint64_t offset)
{
    if (!IsOpen())
        return false;

    return m_input->Seek(offset);
}

bool BinaryReader::GetPosition(uint64_t& position)
{
    if (!IsOpen())
        return false;

    return m_input->GetPosition(position);
}

uint64_t BinaryReader::GetSize() const noexcept
{
    if (!IsOpen())
        return 0;

    return m_input->GetSize();
}
