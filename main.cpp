#include "Config/ConfigManager.h"
#include "Logging/Log.h"
#include "Logging/CompositeLogger.h"
#include "Database/AttendanceManager.h"
#include <iostream>

int main()
{
    // 1. 설정 초기화
    ConfigManager::Initialize("config.json");
    auto cfg = ConfigManager::Get();

    // 2. 멀티 싱크 로거 초기화
    auto composite = std::make_unique<CompositeLogger>();
    // (여기에 Log4cxx나 MfcEditLogger를 AddLogger로 추가)
    Log::Init(std::move(composite), cfg.logPath, LV_DEBUG);

    LOG(LV_ESSENTIAL, "Backend Framework Started.");

    // 3. 비동기 매니저 실행
    AttendanceManager dbMgr(cfg.dbConn, cfg.poolSize);

    // 4. 메인 루프 (서버 대기)
    while (true)
    {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}