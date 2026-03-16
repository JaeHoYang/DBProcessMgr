#include "Generic/CSVParser.h"
#include "Logging/Log.h"
#include <fstream>
#include <sstream>

std::vector<OUT_STUDENT_INFO> CSVParser::ParseStudentCSV(const std::string& filePath)
{
    std::vector<OUT_STUDENT_INFO> results;
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        LOG(LV_ERROR, "Failed to open CSV: " + filePath);
        return results;
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string item;
        std::vector<std::string> row;

        while (std::getline(ss, item, ','))
        {
            row.push_back(item);
        }

        if (row.size() >= 4)
        {
            OUT_STUDENT_INFO info = { 0 };
            info.userNo = std::stoi(row[0]);
            
            // string을 wchar_t로 변환 (멀티바이트 -> 유니코드)
            mbstowcs(info.studentName, row[1].c_str(), 32);
            mbstowcs(info.studentID, row[2].c_str(), 20);
            mbstowcs(info.accountInfo, row[3].c_str(), 128);

            results.push_back(info);
        }
    }

    return results;
}