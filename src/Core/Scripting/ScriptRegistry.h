#ifndef CORE_SCRIPTING_SCRIPT_REGISTRY_H_
#define CORE_SCRIPTING_SCRIPT_REGISTRY_H_

#include <vector>

#include "CoreExport.h"
#include "ScriptEngine.h"

namespace DreamEngine::Core::Scripting
{

class CORE_API ScriptRegistry final
{
   public:
    static void Synchronize(const std::vector<ScriptInfo>& scriptInfos);
};

}  // namespace DreamEngine::Core::Scripting

#endif