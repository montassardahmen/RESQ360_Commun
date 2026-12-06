#pragma once
#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    static DatabaseManager& instance();
    bool connectFromEnvironment();
    bool isOpen() const;
    QString lastError() const;
    QSqlDatabase database() const;
    void close();

private:
    DatabaseManager() = default;
    QSqlDatabase m_db;
    QString m_lastError;
};
