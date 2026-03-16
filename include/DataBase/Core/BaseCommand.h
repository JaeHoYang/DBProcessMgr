#pragma once
#include <atldbcli.h>

class BaseCommand
{
public:
    BaseCommand();
    virtual ~BaseCommand();

protected:
    // 모든 쿼리에서 공통으로 사용할 타임아웃 설정 유틸리티
    void SetTimeout(CDBPropSet& props, int seconds);
};