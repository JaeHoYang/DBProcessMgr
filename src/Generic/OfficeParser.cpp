#include "Generic/OfficeParser.h"
#include "Generic/CSVParser.h"
#include "Generic/ExcelParser.h"
#include "Logging/Log.h" // 로그 기록을 위해 추가
#include <filesystem>

std::vector<OUT_STUDENT_INFO> OfficeParser::Parse(const std::string& filePath)
{
    std::string ext = std::filesystem::path(filePath).extension().string();

    if (ext == ".csv")
    {
        return CSVParser::ParseStudentCSV(filePath);
    }
    else if (ext == ".xlsx")
    {
        // ✨ ExcelParser 호출 부분을 주석 처리하고 경고 로그를 남깁니다.
        LOG(LV_WARN, "Excel parsing is currently disabled (OpenXLSX missing): " + filePath);
        return {};
    }

    LOG(LV_ERROR, "Unsupported file extension: " + ext);
    return {};
}