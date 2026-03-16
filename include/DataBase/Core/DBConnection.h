#pragma once
#include <atldbcli.h>
#include <string>

class DBConnection
{
public:
    DBConnection();
    ~DBConnection();

    bool Connect(const std::wstring& connStr);
    void Disconnect();
    CSession& GetSession();

private:
    CDataSource m_dataSource;
    CSession m_session;
    bool m_isConnected;
};