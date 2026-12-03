#ifndef CORE_LOGGERS_LOGGER_H
#define CORE_LOGGERS_LOGGER_H

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <source_location>
#include <string>
#include <string_view>
#include <thread>
#include <typeinfo>
#include <vector>

#include "Log.h"
#include "LogLevel.h"
#include "LogSink.h"

namespace DreamEngine::Core::Loggers
{
class CORE_API Logger final
{
   public:
    template <typename T>
    static void LogTrace(std::string_view message, const std::source_location& location = std::source_location::current())
    {
        LogWithType(LogLevel::Trace, typeid(T), message, location);
    }

    template <typename T>
    static void LogDebug(std::string_view message, const std::source_location& location = std::source_location::current())
    {
        LogWithType(LogLevel::Debug, typeid(T), message, location);
    }

    template <typename T>
    static void LogInfo(std::string_view message, const std::source_location& location = std::source_location::current())
    {
        LogWithType(LogLevel::Info, typeid(T), message, location);
    }

    template <typename T>
    static void LogWarning(std::string_view message, const std::source_location& location = std::source_location::current())
    {
        LogWithType(LogLevel::Warning, typeid(T), message, location);
    }

    template <typename T>
    static void LogError(std::string_view message, const std::source_location& location = std::source_location::current())
    {
        LogWithType(LogLevel::Error, typeid(T), message, location);
    }

    static void Attach(LogSink* sink);

    static void Detach(LogSink* sink);

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

   private:
    std::vector<LogSink*> m_logSinks;
    std::queue<Log> m_logs;
    std::atomic<bool> m_stopFlag{false};
    std::mutex m_mutex;
    std::condition_variable m_cv;
    std::thread m_loggerThread;

    Logger();

    ~Logger();

    static Logger& GetInstance();
    static void LogWithType(LogLevel logLevel, const std::type_info& typeInfo, std::string_view message, const std::source_location& location);
    static std::string CleanTypeName(const std::type_info& typeInfo);

    void LogMessage(LogLevel logLevel, std::string_view className, std::string_view message, const std::source_location& location);
    void AttachInternal(LogSink* sink);
    void DetachInternal(LogSink* sink);
    void HandleMessagesInternal();
};
}  // namespace DreamEngine::Core::Loggers
#endif