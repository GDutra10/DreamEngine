#ifndef CORE_LOGGERS_LOG_H
#define CORE_LOGGERS_LOG_H

#include <string>
#include <chrono>
#include "LogLevel.h"

namespace DreamEngine::Core::Loggers
{
struct CORE_API Log
{
    int line;
    int column;
    LogLevel logLevel;
    std::chrono::time_point<std::chrono::system_clock> dateTime;
    std::string message;
    std::string className;
    std::string methodName;
};
}  // namespace DreamEngine::Core::Loggers
#endif