#pragma once
#include <string>

class DBLogger 
{
public:
    static void LogRequest(const std::string& info, size_t qSize);
    static void LogResult(bool success, const std::string& info, long long ms, size_t qSize, int retry);
};