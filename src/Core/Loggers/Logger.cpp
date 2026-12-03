#include "Logger.h"

using namespace DreamEngine::Core::Loggers;

void Logger::Attach(LogSink* sink)
{
    GetInstance().AttachInternal(sink);
}

void Logger::Detach(LogSink* sink)
{
    GetInstance().DetachInternal(sink);
}

Logger::Logger()
{
    m_logSinks = std::vector<LogSink*>();
    m_logs = std::queue<Log>();

    // initialize the thread
    m_loggerThread = std::thread(&Logger::HandleMessagesInternal, this);
    //m_loggerThread.detach(); // detach to run independently
}

Logger::~Logger()
{
    m_stopFlag.store(true);

    // just wait to finish the thread
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    m_cv.notify_all();  // Wake up the thread to finish
    if (m_loggerThread.joinable())
    {
        m_loggerThread.join();  // Properly wait for the thread to finish
    }
}

Logger& Logger::GetInstance()
{
    static Logger instance;
    return instance;
}

void Logger::LogWithType(LogLevel logLevel, const std::type_info& typeInfo, std::string_view message, const std::source_location& location)
{
    GetInstance().LogMessage(logLevel, CleanTypeName(typeInfo), message, location);
}

std::string Logger::CleanTypeName(const std::type_info& typeInfo)
{
#if defined(_MSC_VER)
    std::string_view name = typeInfo.name();
    if (name.starts_with("class "))
        name.remove_prefix(6);
    else if (name.starts_with("struct "))
        name.remove_prefix(7);
    return std::string(name);
#elif defined(__GNUC__) || defined(__clang__)
    int status = 0;
    std::unique_ptr<char, void (*)(void*)> demangled(abi::__cxa_demangle(typeInfo.name(), nullptr, nullptr, &status), std::free);
    return (status == 0 && demangled) ? std::string(demangled.get()) : std::string(typeInfo.name());
#else
    return typeInfo.name();
#endif
}

void Logger::LogMessage(const LogLevel logLevel, std::string_view className, std::string_view message, const std::source_location& location)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    Log log;
    log.dateTime = std::chrono::system_clock::now();
    log.logLevel = logLevel;
    log.className = className;
    log.message = message;
    log.line = location.line();
    log.column = location.column();

    m_logs.push(log);
    m_cv.notify_one();  // Notify the logging thread
}

void Logger::AttachInternal(LogSink* sink)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    const auto iterator = std::find(m_logSinks.begin(), m_logSinks.end(), sink);

    if (iterator == m_logSinks.end() || m_logSinks.empty())
    {
        m_logSinks.push_back(sink);
    }
}

void Logger::DetachInternal(LogSink* sink)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    const auto iterator = std::remove(m_logSinks.begin(), m_logSinks.end(), sink);
    m_logSinks.erase(iterator, m_logSinks.end());
}

void Logger::HandleMessagesInternal()
{
    while (!m_stopFlag.load())
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, [this] { return !m_logs.empty() || m_stopFlag.load(); });
        while (!m_logs.empty())
        {
            const auto& log = m_logs.front();
            for (const auto logger : m_logSinks)
            {
                logger->Process(log);
            }
            m_logs.pop();
        }
    }
}
