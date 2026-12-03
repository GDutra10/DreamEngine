#include "ConsoleLogSink.h"

using namespace DreamEngine::Core::Helpers;

void DreamEngine::Core::Loggers::ConsoleLogSink::Process(const Log& log)
{
    std::cout 
        << GetColor(log.logLevel) 
        << DateHelper::ToString(log.dateTime) 
        << " " 
        << LoggerHelper::GetLogLevel(log) 
        << " " 
        << log.className 
        << " -> "
        << log.message 
        << LOG_RESET
        << "\n";
}

std::string_view DreamEngine::Core::Loggers::ConsoleLogSink::GetColor(const LogLevel logLevel)
{
    switch (logLevel)
    {
        case LogLevel::Trace:
            return LOG_BLUE;
        case LogLevel::Debug:
            return LOG_GREEN;
        case LogLevel::Info:
            return LOG_RESET;
        case LogLevel::Warning:
            return LOG_YELLOW;
        case LogLevel::Error:
            return LOG_RED;
        default:
            return LOG_RESET;
    }
}