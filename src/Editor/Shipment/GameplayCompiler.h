#ifndef EDITOR_SHIPMENT_GAMEPLAY_COMPILER_H_
#define EDITOR_SHIPMENT_GAMEPLAY_COMPILER_H_

#include <filesystem>

#include "GameplayCompilationResult.h"

namespace DreamEngine::Editor::Shipment
{

class GameplayCompiler final
{
   public:
    static GameplayCompilationResult Compile(const std::filesystem::path& projectFile, const std::filesystem::path& stagingDirectory, const std::filesystem::path& frameworkPath);
};

}  // namespace DreamEngine::Editor::Shipment

#endif