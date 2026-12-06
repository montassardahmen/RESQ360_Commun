
#pragma once

#include "BaseRepository.h"

#include <QDateTime>
#include <QList>
#include <QString>

struct AuditLog
{
    int logId = 0;
    int userId = 0;
    QString actionType;
    QString entityName;
    int entityId = 0;
    QDateTime actionAt;
    QString details;
};

class AuditRepository : public BaseRepository
{
public:
    AuditRepository() = default;

    QList<AuditLog> findAll();

    QList<AuditLog> findByUserId(int userId);

    QList<AuditLog> findByEntity(
        const QString& entityName,
        int entityId
    );

    bool recordAction(const AuditLog& log);
};
