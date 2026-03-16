#pragma once
#include <string>
#include <mutex>

class ConfigManager 
{
public:
    struct Data 
    {
        std::wstring dbConn;
        int poolSize;
        int maxQueueSize;
        int queryTimeout;
        int maxRetries;
        int slowQueryThreshold;
        std::string logPath;
        std::string logLevel;
    };

    static void Initialize(const std::string& path);
    static Data Get();

private:
    static void Load();
    static Data m_data;
    static std::mutex m_mtx;
    static std::string m_path;
};