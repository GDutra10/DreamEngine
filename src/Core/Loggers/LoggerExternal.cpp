#include "LoggerExternal.h"
#include "Logger.h"

extern "C" {

    CORE_API void coreLogTrace(const std::string& message)
    {
        return DreamEngine::Core::Loggers::Logger::LogTrace<CoreAPI>(message);
    }

    CORE_API void coreLogDebug(const std::string& message)
    {
        return DreamEngine::Core::Loggers::Logger::LogDebug<CoreAPI>(message);
    }

    CORE_API void coreLogInfo(const std::string& message)
    {
        return DreamEngine::Core::Loggers::Logger::LogInfo<CoreAPI>(message);
    }

    CORE_API void coreLogWarning(const std::string& message)
    {
        return DreamEngine::Core::Loggers::Logger::LogWarning<CoreAPI>(message);
    }

    CORE_API void coreLogError(const std::string& message)
    {
        return DreamEngine::Core::Loggers::Logger::LogError<CoreAPI>(message);
    }
}
