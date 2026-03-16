#pragma once
#include "Database/Core/BaseCommand.h"
#include "Common/StudentInfo.h"
#include <vector>

class StudentProvider : public BaseCommand
{
public:
    // 학생 정보를 DB에 삽입 (OLE DB 세션 사용)
    bool InsertStudent(CSession& session, const OUT_STUDENT_INFO& info);

    // 필요 시 추가 가능한 인터페이스 예시
    // bool GetAllStudents(CSession& session, std::vector<OUT_STUDENT_INFO>& outList);
};