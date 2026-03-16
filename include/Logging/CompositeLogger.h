#pragma once
#include "ILogger.h"
#include <vector>
#include <memory>

class CompositeLogger : public ILogger 
{
public:
    void AddLogger(std::unique_ptr<ILogger> logger);
    void Init(const std::string& path) override;
    void Write(LogLevel level, const std::string& msg) override;

private:
    std::vector<std::unique_ptr<ILogger>> m_loggers;
};