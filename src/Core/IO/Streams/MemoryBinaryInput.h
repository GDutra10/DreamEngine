#ifndef CORE_IO_STREAMS_MEMORY_BINARY_INPUT_H_
#define CORE_IO_STREAMS_MEMORY_BINARY_INPUT_H_

#include "IBinaryInput.h"
#include "../../CoreExport.h"

namespace DreamEngine::Core::IO::Streams
{

class CORE_API MemoryBinaryInput final : public IBinaryInput
{
   public:
    MemoryBinaryInput() = default;
    ~MemoryBinaryInput() override = default;

    bool Open(std::span<const uint8_t> buffer);
    bool Read(std::span<uint8_t> buffer) override;
    bool Seek(uint64_t offset) override;
    bool GetPosition(uint64_t& position) override;
    uint64_t GetSize() const noexcept override;
    bool IsOpen() const noexcept override;
    bool Close() override;

   private:
    std::span<const uint8_t> m_buffer;
    uint64_t m_position = 0;
    bool m_isOpen = false;
};

}  // namespace DreamEngine::Core::IO::Streams
#endif