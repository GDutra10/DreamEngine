#ifndef EDITOR_SHIPMENT_GAME_EXPORT_RESULT_H_
#define EDITOR_SHIPMENT_GAME_EXPORT_RESULT_H_

#include <filesystem>
#include <string>

namespace DreamEngine::Editor::Shipment
{

struct GameExportResult
{
    bool isOk = false;

    std::string errorMessage;

    std::filesystem::path outputDirectory;
    std::filesystem::path executablePath;

    double elapsedSeconds = 0.0;
};

}  // namespace DreamEngine::Editor::Shipment

#endif