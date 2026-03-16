#include "Logging/Log.h"

std::unique_ptr<ILogger> Log::m_engine = nullptr;
LogLevel Log::m_filterLevel = LV_INFO;
std::mutex Log::m_mutex;

void Log::Init(std::unique_ptr<ILogger> engine, const std::string& path, LogLevel filter)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_engine = std::move(engine);
    m_filterLevel = filter;

    if (m_engine)
    {
        m_engine->Init(path);
    }
}

void Log::SetLevel(LogLevel level)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_filterLevel = level;
}

void Log::Write(LogLevel level, const char* func, int line, const std::string& msg)
{
    // 필터링: 설정된 레벨보다 낮은 로그는 무시 (단, ESSENTIAL/SLOW는 무조건 기록)
    if (level != LV_ESSENTIAL && level != LV_SLOW && level < m_filterLevel)
    {
        return;
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_engine)
    {
        // 파일명, 함수명, 라인 번호를 포함한 최종 메시지 구성
        std::string finalMsg = "[" + std::string(func) + ":" + std::to_string(line) + "] " + msg;
        m_engine->Write(level, finalMsg);
    }
}