#include "Config/ConfigManager.h"
#include <fstream>
#include <nlohmann/json.hpp>

ConfigManager::Data ConfigManager::m_data;
std::mutex ConfigManager::m_mtx;
std::string ConfigManager::m_path;

void ConfigManager::Initialize(const std::string& path) 
{
    m_path = path;
    Load();
}

ConfigManager::Data ConfigManager::Get() 
{
    std::lock_guard<std::mutex> lock(m_mtx);
    return m_data;
}

void ConfigManager::Load() 
{
    std::ifstream file(m_path);
    if (!file.is_open()) return;

    try 
    {
        auto j = nlohmann::json::parse(file, nullptr, true, true);
        std::lock_guard<std::mutex> lock(m_mtx);

        std::string conn = j["database"]["connection"];
        m_data.dbConn = std::wstring(conn.begin(), conn.end());
        m_data.poolSize = j["database"]["pool_size"];
        m_data.maxQueueSize = j["database"]["max_queue_size"];
        m_data.queryTimeout = j["database"]["query_timeout_sec"];
        m_data.maxRetries = j["database"]["max_retries"];
        m_data.slowQueryThreshold = j["database"]["slow_query_threshold_ms"];
        m_data.logPath = j["logging"]["path"];
        m_data.logLevel = j["logging"]["level"];
    }
    catch (...) { /* 예외 처리 */ }
}