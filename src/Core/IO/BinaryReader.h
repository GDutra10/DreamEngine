#ifndef CORE_IO_BINARY_READER_H_
#define CORE_IO_BINARY_READER_H_

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <span>
#include <string>

#include "CoreExport.h"
#include "Streams/IBinaryInput.h"

namespace DreamEngine::Core::IO
{
class CORE_API BinaryReader final
{
   public:
    BinaryReader() = default;
    ~BinaryReader() = default;

    BinaryReader(const BinaryReader&) = delete;
    BinaryReader& operator=(const BinaryReader&) = delete;

    bool Open(const std::filesystem::path& path);
    bool Open(std::unique_ptr<Streams::IBinaryInput> input);
    bool OpenMemory(std::span<const uint8_t> buffer);

    bool Close();

    bool IsOpen() const noexcept;

    bool ReadUInt8(uint8_t& value);
    bool ReadUInt16(uint16_t& value);
    bool ReadUInt32(uint32_t& value);
    bool ReadUInt64(uint64_t& value);
    bool ReadBytes(std::span<uint8_t> buffer);
    bool ReadString(std::string& value, uint32_t maxLength = std::numeric_limits<uint32_t>::max());
    bool ReadInt32(int32_t& value);
    bool ReadFloat(float& value);
    bool ReadDouble(double& value);
    bool ReadBool(bool& value);

    bool Seek(uint64_t offset);
    bool GetPosition(uint64_t& position);

    uint64_t GetSize() const noexcept;

   private:
    std::unique_ptr<Streams::IBinaryInput> m_input;
};
}  // namespace DreamEngine::Core::IO
#endif