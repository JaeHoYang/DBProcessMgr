#pragma once
#include <string>

enum LogLevel { LV_DEBUG, LV_INFO, LV_WARN, LV_ERROR, LV_ESSENTIAL, LV_SLOW };

class ILogger 
{
public:
    virtual ~ILogger() {}
    virtual void Init(const std::string& path) = 0;
    virtual void Write(LogLevel level, const std::string& msg) = 0;
};