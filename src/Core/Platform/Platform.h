#ifndef CORE_PLATFORM_PLATFORM_H_
#define CORE_PLATFORM_PLATFORM_H_

#include <filesystem>

#include "CoreExport.h"

namespace DreamEngine::Core::Platform
{

class CORE_API Platform final
{
   public:
    static std::filesystem::path GetExecutablePath();

    static std::filesystem::path GetExecutableDirectory();

    static bool ArePathComponentsEqual(const std::filesystem::path& first, const std::filesystem::path& second);
};

}  // namespace DreamEngine::Core::Platform

#endif