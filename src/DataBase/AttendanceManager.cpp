#include "Database/AttendanceManager.h"
#include "Database/Core/DBConnection.h"
#include "Database/Core/DBLogger.h"
#include "Database/Providers/StudentProvider.h"
#include "Config/ConfigManager.h"
#include <chrono>
#include <atlbase.h>

thread_local DBConnection t_dbConn;

AttendanceManager::AttendanceManager(const std::wstring& connStr, size_t poolSize) 
{
    m_pool = std::make_unique<ThreadPool>(poolSize, 
        [connStr] 
        { 
            CoInitializeEx(NULL, COINIT_MULTITHREADED); 
            t_dbConn.Connect(connStr); 
        },
        [] 
        { 
            t_dbConn.Disconnect(); 
            CoUninitialize(); 
        }
    );
}

void AttendanceManager::SaveStudentAsync(const OUT_STUDENT_INFO& info, std::function<void(bool, long long)> callback) 
{
    std::string queryInfo = "Insert Student ID: " + std::to_string(info.userNo);
    
    auto task = [info](CSession& session) -> bool 
    {
        StudentProvider provider;
        return provider.InsertStudent(session, info);
    };

    ExecuteWithRetry(0, queryInfo, task, callback);
}

void AttendanceManager::ExecuteWithRetry(int retry, std::string info, std::function<bool(CSession&)> task, std::function<void(bool, long long)> callback) 
{
    auto cfg = ConfigManager::Get();
    
    m_pool->Enqueue([this, retry, info, task, callback, cfg] 
    {
        auto start = std::chrono::steady_clock::now();
        bool success = task(t_dbConn.GetSession());
        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

        DBLogger::LogResult(success, info, ms, m_pool->GetQueueSize(), retry);

        if (success) 
        {
            if (callback) callback(true, ms);
        }
        else if (retry < cfg.maxRetries) 
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            ExecuteWithRetry(retry + 1, info, task, callback);
        }
        else 
        {
            if (callback) callback(false, ms);
        }
    }, cfg.maxQueueSize);
}