#pragma once
#include <vector>
#include <string>
#include "Common/StudentInfo.h"

class OfficeParser
{
public:
    // 확장자를 체크하여 CSV 또는 Excel 파서로 분기 실행
    static std::vector<OUT_STUDENT_INFO> Parse(const std::string& filePath);
};