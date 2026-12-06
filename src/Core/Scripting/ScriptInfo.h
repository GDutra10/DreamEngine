#ifndef CORE_SCRIPTING_SCRIPT_INFO_H_
#define CORE_SCRIPTING_SCRIPT_INFO_H_

#include <string>

#include "CoreExport.h"

namespace DreamEngine::Core::Scripting
{

struct CORE_API ScriptInfo
{
    std::string AssemblyName;
    std::string Name;
};

}  // namespace DreamEngine::Core::Scripting

#endif