#ifndef CORE_IO_BINARY_WRITER_H_
#define CORE_IO_BINARY_WRITER_H_

#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <cstdint>
#include <filesystem>
#include <span>
#include <string_view>

#include "CoreExport.h"
#include "Streams/IBinaryOutput.h"

namespace DreamEngine::Core::IO
{
class CORE_API BinaryWriter final
{
   public:
    BinaryWriter() = default;
    ~BinaryWriter() = default;

    BinaryWriter(const BinaryWriter&) = delete;
    BinaryWriter& operator=(const BinaryWriter&) = delete;

    bool Open(const std::filesystem::path& filePath);
    bool Open(std::unique_ptr<Streams::IBinaryOutput> output);
    bool OpenMemory();
    bool Close();

    bool IsOpen() const noexcept;

    bool WriteUInt8(uint8_t value);
    bool WriteUInt16(uint16_t value);
    bool WriteUInt32(uint32_t value);
    bool WriteUInt64(uint64_t value);
    bool WriteString(std::string_view value);
    bool WriteBytes(std::span<const uint8_t> data);    
    bool WriteInt32(int32_t value);
    bool WriteFloat(float value);
    bool WriteDouble(double value);
    bool WriteBool(bool value);

    bool Seek(uint64_t offset);
    bool GetPosition(uint64_t& position);
    bool TakeBuffer(std::vector<uint8_t>& buffer);
   private:
    std::unique_ptr<Streams::IBinaryOutput> m_output;
};
}  // namespace DreamEngine::Core::IO
#endif