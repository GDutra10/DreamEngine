#ifndef CORE_IO_STREAMS_MEMORY_BINARY_OUTPUT_H_
#define CORE_IO_STREAMS_MEMORY_BINARY_OUTPUT_H_

#include <vector>

#include "IBinaryOutput.h"

#include "../../CoreExport.h"

namespace DreamEngine::Core::IO::Streams
{

class CORE_API MemoryBinaryOutput final : public IBinaryOutput
{
   public:
    MemoryBinaryOutput() = default;
    ~MemoryBinaryOutput() override = default;

    bool Open();
    bool Write(std::span<const uint8_t> data) override;
    bool Seek(uint64_t offset) override;
    bool GetPosition(uint64_t& position) override;
    bool IsOpen() const noexcept override;
    bool Close() override;
    const std::vector<uint8_t>& GetBuffer() const noexcept;
    bool TakeBuffer(std::vector<uint8_t>& buffer);

   private:
    std::vector<uint8_t> m_buffer;
    uint64_t m_position = 0;
    bool m_isOpen = false;
};

}  // namespace DreamEngine::Core::IO::Streams
#endif