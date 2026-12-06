#ifndef EDITOR_SHIPMENT_GAMEPLAY_COMPILATION_RESULT_H_
#define EDITOR_SHIPMENT_GAMEPLAY_COMPILATION_RESULT_H_

#include <filesystem>
#include <string>

namespace DreamEngine::Editor::Shipment
{

struct GameplayCompilationResult
{
    bool isOk = false;

    std::string errorMessage;

    std::filesystem::path assemblyPath;
};

}  // namespace DreamEngine::Editor::Shipment

#endif