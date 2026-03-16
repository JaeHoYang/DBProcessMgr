#include "Database/Core/DBLogger.h"
#include "Logging/Log.h"
#include "Config/ConfigManager.h"

void DBLogger::LogRequest(const std::string& info, size_t qSize)
{
    // DB 요청 발생 시 큐 상태와 함께 기록
    LOG(LV_INFO, "[DB_REQ] " + info + " | Queue: " + std::to_string(qSize));
}

void DBLogger::LogResult(bool success, const std::string& info, long long ms, size_t qSize, int retry)
{
    auto cfg = ConfigManager::Get();

    // 기본 결과 메시지 구성
    std::string msg = "[DB_RES] " + info +
        " | Time: " + std::to_string(ms) + "ms" +
        " | Q: " + std::to_string(qSize) +
        " | Retry: " + std::to_string(retry);

    if (success)
    {
        // 성공 시 중요한 정보로 기록
        LOG(LV_ESSENTIAL, msg);

        // 설정된 임계치보다 오래 걸린 경우 슬로우 쿼리로 별도 기록
        if (ms >= cfg.slowQueryThreshold)
        {
            LOG(LV_SLOW, "[SLOW_QUERY] " + msg);
        }
    }
    else
    {
        // 실패 시 에러 로그 기록
        LOG(LV_ERROR, "[DB_FAIL] " + msg);
    }
}