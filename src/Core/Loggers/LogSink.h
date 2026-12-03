#ifndef CORE_LOGGERS_LOG_SINK_H
#define CORE_LOGGERS_LOG_SINK_H

#include <chrono>
#include <string>
#include "Log.h"

namespace DreamEngine::Core::Loggers
{
class CORE_API LogSink abstract
{
   public:
    virtual ~LogSink() = default;
    virtual void Process(const Log& log) = 0;
};
}  // namespace DreamEngine::Core::Loggers
#endif