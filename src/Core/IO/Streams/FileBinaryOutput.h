#ifndef CORE_IO_STREAMS_FILE_BINARY_OUTPUT_H_
#define CORE_IO_STREAMS_FILE_BINARY_OUTPUT_H_

#include <filesystem>
#include <fstream>

#include "IBinaryOutput.h"

#include "../../CoreExport.h"

namespace DreamEngine::Core::IO::Streams
{

class CORE_API FileBinaryOutput final : public IBinaryOutput
{
   public:
    FileBinaryOutput() = default;
    ~FileBinaryOutput() override = default;

    bool Open(const std::filesystem::path& path);
    bool Write(std::span<const uint8_t> data) override;
    bool Seek(uint64_t offset) override;
    bool GetPosition(uint64_t& position) override;
    bool IsOpen() const noexcept override;
    bool Close() override;

   private:
    std::ofstream m_stream;
};
}  // namespace DreamEngine::Core::IO::Streams
#endif