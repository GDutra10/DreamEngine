#ifndef CORE_IO_STREAMS_I_BINARY_INPUT_H_
#define CORE_IO_STREAMS_I_BINARY_INPUT_H_

#include <cstdint>
#include <span>

namespace DreamEngine::Core::IO::Streams
{
class IBinaryInput
{
   public:
    virtual ~IBinaryInput() = default;
    virtual bool Read(std::span<uint8_t> buffer) = 0;
    virtual bool Seek(uint64_t offset) = 0;
    virtual bool GetPosition(uint64_t& position) = 0;
    virtual uint64_t GetSize() const noexcept = 0;
    virtual bool IsOpen() const noexcept = 0;
    virtual bool Close() = 0;
};
}  // namespace DreamEngine::Core::IO::Streams
#endif