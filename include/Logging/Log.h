#pragma once
#include "Logging/ILogger.h"
#include <memory>
#include <mutex>

class Log
{
public:
    // 엔진 초기화 (CompositeLogger 등을 주입)
    static void Init(std::unique_ptr<ILogger> engine, const std::string& path, LogLevel filter);

    // 로그 레벨 변경
    static void SetLevel(LogLevel level);

    // 실제 로그 쓰기 (매크로를 통해 호출됨)
    static void Write(LogLevel level, const char* func, int line, const std::string& msg);

private:
    static std::unique_ptr<ILogger> m_engine;
    static LogLevel m_filterLevel;
    static std::mutex m_mutex;
};

// 편리한 사용을 위한 매크로 정의
#define LOG(level, msg) Log::Write(level, __FUNCTION__, __LINE__, msg)