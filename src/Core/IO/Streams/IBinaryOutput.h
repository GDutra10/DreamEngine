#ifndef CORE_IO_STREAMS_I_BINARY_OUTPUT_H_
#define CORE_IO_STREAMS_I_BINARY_OUTPUT_H_

#include <cstdint>
#include <span>

namespace DreamEngine::Core::IO::Streams
{

class IBinaryOutput
{
   public:
    virtual ~IBinaryOutput() = default;
    virtual bool Write(std::span<const uint8_t> data) = 0;
    virtual bool Seek(uint64_t offset) = 0;
    virtual bool GetPosition(uint64_t& position) = 0;
    virtual bool IsOpen() const noexcept = 0;
    virtual bool Close() = 0;
};
}  // namespace DreamEngine::Core::IO::Streams
#endif