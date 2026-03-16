#pragma once
#include <vector>
#include <string>
#include "Common/StudentInfo.h"

class CSVParser
{
public:
    // CSV 파일에서 학생 정보를 추출하여 리스트로 반환
    static std::vector<OUT_STUDENT_INFO> ParseStudentCSV(const std::string& filePath);
};