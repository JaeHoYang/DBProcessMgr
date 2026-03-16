#include "Database/Core/DBConnection.h"

DBConnection::DBConnection() : m_isConnected(false) {}

DBConnection::~DBConnection() { Disconnect(); }

bool DBConnection::Connect(const std::wstring& connStr)
{
    if (m_isConnected) return true;
    HRESULT hr = m_dataSource.OpenFromInitializationString(connStr.c_str());
    if (SUCCEEDED(hr))
    {
        hr = m_session.Open(m_dataSource);
        m_isConnected = SUCCEEDED(hr);
    }
    return m_isConnected;
}

void DBConnection::Disconnect()
{
    if (m_isConnected)
    {
        m_session.Close();
        m_dataSource.Close();
        m_isConnected = false;
    }
}

CSession& DBConnection::GetSession() { return m_session; }