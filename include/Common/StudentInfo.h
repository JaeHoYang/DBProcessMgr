#pragma once

struct OUT_STUDENT_INFO 
{
    int userNo;
    wchar_t studentName[32];
    wchar_t studentID[20];
    wchar_t accountInfo[128];
    unsigned int attendanceData;
};