# 🚀 DBProcessMgr (Attendance System Backend)
비동기 스레드 풀 기반의 C++ 데이터베이스 처리 엔진입니다.

### 🛠 Tech Stack
- **Language**: C++ 17
- **Build System**: CMake
- **Database**: OLE DB (ATL)
- **Library**: nlohmann/json, Log4cxx (Planned)

### ✨ Key Features
- **Asynchronous Processing**: ThreadPool을 이용한 비차단 DB 작업
- **Modular Architecture**: Generic, Logging, Config, Database 레이어 분리
- **Robustness**: 자동 재시도 로직 및 슬로우 쿼리 로깅 시스템