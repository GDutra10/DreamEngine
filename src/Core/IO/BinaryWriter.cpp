#include "BinaryWriter.h"

#include <array>
#include <limits>
#include <utility>
#include <bit>

#include "Streams/FileBinaryOutput.h"
#include "Streams/MemoryBinaryOutput.h"

using namespace DreamEngine::Core::IO;
using namespace DreamEngine::Core::IO::Streams;

bool BinaryWriter::Open(const std::filesystem::path& filePath)
{
    if (IsOpen())
        return false;

    auto output = std::make_unique<FileBinaryOutput>();

    if (!output->Open(filePath))
        return false;

    return Open(std::move(output));
}

bool BinaryWriter::OpenMemory()
{
    if (IsOpen())
        return false;

    auto output = std::make_unique<MemoryBinaryOutput>();

    if (!output->Open())
        return false;

    return Open(std::move(output));
}

bool BinaryWriter::Open(std::unique_ptr<IBinaryOutput> output)
{
    if (IsOpen() || !output || !output->IsOpen())
        return false;

    m_output = std::move(output);

    return true;
}

bool BinaryWriter::Close()
{
    if (!m_output)
        return true;

    const bool result = m_output->Close();

    m_output.reset();

    return result;
}

bool BinaryWriter::IsOpen() const noexcept
{
    return m_output && m_output->IsOpen();
}

bool BinaryWriter::WriteUInt8(uint8_t value)
{
    return WriteBytes(std::span<const uint8_t>(&value, 1));
}

bool BinaryWriter::WriteUInt16(uint16_t value)
{
    const std::array<uint8_t, 2> bytes = {static_cast<uint8_t>(value), static_cast<uint8_t>(value >> 8)};

    return WriteBytes(bytes);
}

bool BinaryWriter::WriteUInt32(uint32_t value)
{
    const std::array<uint8_t, 4> bytes = {
        static_cast<uint8_t>(value), 
        static_cast<uint8_t>(value >> 8), 
        static_cast<uint8_t>(value >> 16), 
        static_cast<uint8_t>(value >> 24)
    };

    return WriteBytes(bytes);
}

bool BinaryWriter::WriteUInt64(uint64_t value)
{
    const std::array<uint8_t, 8> bytes = {
        static_cast<uint8_t>(value),       
        static_cast<uint8_t>(value >> 8),  
        static_cast<uint8_t>(value >> 16),
        static_cast<uint8_t>(value >> 24), 
        static_cast<uint8_t>(value >> 32), 
        static_cast<uint8_t>(value >> 40),
        static_cast<uint8_t>(value >> 48), 
        static_cast<uint8_t>(value >> 56)
    };

    return WriteBytes(bytes);
}

bool BinaryWriter::WriteString(std::string_view value)
{
    if (value.size() > std::numeric_limits<uint32_t>::max())
        return false;

    if (!WriteUInt32(static_cast<uint32_t>(value.size())))
        return false;

    return WriteBytes(std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(value.data()), value.size()));
}

bool BinaryWriter::WriteBytes(std::span<const uint8_t> data)
{
    if (!IsOpen())
        return false;

    return m_output->Write(data);
}

bool BinaryWriter::WriteInt32(int32_t value)
{
    return WriteUInt32(std::bit_cast<uint32_t>(value));
}

bool BinaryWriter::WriteFloat(float value)
{
    static_assert(sizeof(float) == sizeof(uint32_t));
    static_assert(std::numeric_limits<float>::is_iec559);

    return WriteUInt32(std::bit_cast<uint32_t>(value));
}

bool BinaryWriter::WriteDouble(double value)
{
    static_assert(sizeof(double) == sizeof(uint64_t));
    static_assert(std::numeric_limits<double>::is_iec559);

    return WriteUInt64(std::bit_cast<uint64_t>(value));
}

bool BinaryWriter::WriteBool(bool value)
{
    return WriteUInt8(value ? 1u : 0u);
}

bool BinaryWriter::Seek(uint64_t offset)
{
    if (!IsOpen())
        return false;

    return m_output->Seek(offset);
}

bool BinaryWriter::GetPosition(uint64_t& position)
{
    if (!IsOpen())
        return false;

    return m_output->GetPosition(position);
}

bool BinaryWriter::TakeBuffer(std::vector<uint8_t>& buffer)
{
    if (!IsOpen())
        return false;

    auto* output = dynamic_cast<MemoryBinaryOutput*>(m_output.get());

    if (!output)
        return false;

    if (!output->TakeBuffer(buffer))
        return false;

    m_output.reset();

    return true;
}
