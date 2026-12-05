#ifndef CORE_IO_STREAMS_FILE_BINARY_INPUT_H_
#define CORE_IO_STREAMS_FILE_BINARY_INPUT_H_

#include <filesystem>
#include <fstream>

#include "IBinaryInput.h"

#include "../../CoreExport.h"

namespace DreamEngine::Core::IO::Streams
{

class CORE_API FileBinaryInput final : public IBinaryInput
{
   public:
    FileBinaryInput() = default;
    ~FileBinaryInput() override = default;

    bool Open(const std::filesystem::path& path);
    bool Read(std::span<uint8_t> buffer) override;
    bool Seek(uint64_t offset) override;
    bool GetPosition(uint64_t& position) override;
    uint64_t GetSize() const noexcept override;
    bool IsOpen() const noexcept override;
    bool Close() override;

   private:
    std::ifstream m_stream;
    uint64_t m_size = 0;
};
}  // namespace DreamEngine::Core::IO::Streams
#endif