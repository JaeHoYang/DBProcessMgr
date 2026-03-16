#include "Generic/ExcelParser.h"
#include "Logging/Log.h"
#include <OpenXLSX.hpp>

std::vector<OUT_STUDENT_INFO> ExcelParser::ParseStudentExcel(const std::string& filePath)
{
    std::vector<OUT_STUDENT_INFO> results;
    OpenXLSX::XLDocument doc;

    try
    {
        doc.open(filePath);
        auto wks = doc.workbook().worksheet("Sheet1");
        
        // 2행부터 데이터 읽기 (1행은 헤더 가정)
        for (uint32_t row = 2; row <= wks.rowCount(); ++row)
        {
            OUT_STUDENT_INFO info = { 0 };
            
            info.userNo = wks.cell(row, 1).value().get<int>();
            
            // Excel 데이터를 wchar_t로 복사
            std::string name = wks.cell(row, 2).value().get<std::string>();
            mbstowcs(info.studentName, name.c_str(), 32);

            std::string sid = wks.cell(row, 3).value().get<std::string>();
            mbstowcs(info.studentID, sid.c_str(), 20);

            results.push_back(info);
        }
    }
    catch (...)
    {
        LOG(LV_ERROR, "Excel Parse Error: " + filePath);
    }

    return results;
}