#include "Database/Providers/StudentProvider.h"
#include <atldbcli.h>

bool StudentProvider::InsertStudent(CSession& session, const OUT_STUDENT_INFO& info)
{
    // OLE DB Command 설정 (재호님의 쿼리 로직에 맞춰 수정 가능)
    CCommand<CNoAccessor, CNoRowset> cmd;
    
    // 예시: 매개변수화된 프로시저 호출
    // HRESULT hr = cmd.Open(session, L"INSERT INTO Students ...");
    
    // 여기서는 성공을 가정하는 의사 코드입니다.
    // 실제 구현 시 ATL OLE DB Accessor를 통해 바인딩이 필요합니다.
    return true; 
}