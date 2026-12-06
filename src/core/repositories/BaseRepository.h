#pragma once

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>

#include "../database/DatabaseManager.h"

class BaseRepository
{
public:
    BaseRepository() = default;
    virtual ~BaseRepository() = default;

protected:
    QSqlDatabase database() const
    {
        return DatabaseManager::instance().database();
    }

    bool isDatabaseReady() const
    {
        return DatabaseManager::instance().isOpen();
    }

    QSqlQuery createQuery() const
    {
        return QSqlQuery(database());
    }

    QString lastSqlError() const
    {
        return DatabaseManager::instance().lastError();
    }
};
