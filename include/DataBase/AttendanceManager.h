#pragma once
#include "Generic/ThreadPool.h"
#include "Common/StudentInfo.h"
#include <atldbcli.h>
#include <functional>
#include <memory>

class AttendanceManager 
{
public:
    AttendanceManager(const std::wstring& connStr, size_t poolSize);
    
    void SaveStudentAsync(const OUT_STUDENT_INFO& info, std::function<void(bool, long long)> callback);

private:
    void ExecuteWithRetry(int retry, std::string info, std::function<bool(class CSession&)> task, std::function<void(bool, long long)> callback);
    std::unique_ptr<ThreadPool> m_pool;
};