#ifndef CORE_APPLICATION_OPTION_H_
#define CORE_APPLICATION_OPTION_H_

#include <string>
#include <WindowConfiguration.h>

#include "CoreExport.h"
#include "Render/RenderView.h"
#include "Render/RenderType.h"
#include "Scripting/ScriptEngineOptions.h"

namespace DreamEngine::Core
{

using namespace DreamEngine::Core::Render;

class CORE_API ApplicationOptions
{
   public:
    uint32_t defaultRenderMask = RenderMask::World | RenderMask::UI;
    RenderType renderType = RenderType::openGL;
    WindowConfiguration windowConfiguration;
    Scripting::ScriptEngineOptions scriptEngineOptions;
};
}  // namespace DreamEngine::Core
#endif