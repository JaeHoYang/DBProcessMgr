#include "Logging/CompositeLogger.h"

void CompositeLogger::AddLogger(std::unique_ptr<ILogger> logger) 
{
    if (logger) 
    {
        m_loggers.push_back(std::move(logger));
    }
}

void CompositeLogger::Init(const std::string& path) 
{
    for (auto& logger : m_loggers) 
    {
        logger->Init(path);
    }
}

void CompositeLogger::Write(LogLevel level, const std::string& msg) 
{
    for (auto& logger : m_loggers) 
    {
        logger->Write(level, msg);
    }
}