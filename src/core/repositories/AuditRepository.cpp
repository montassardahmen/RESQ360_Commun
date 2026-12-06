
#include "AuditRepository.h"

#include <QSqlQuery>
#include <QVariant>

QList<AuditLog> AuditRepository::findAll()
{
    QList<AuditLog> logs;

    if (!isDatabaseReady())
        return logs;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT LOG_ID, USER_ID, ACTION_TYPE, ENTITY_NAME, "
        "ENTITY_ID, ACTION_AT, DETAILS "
        "FROM AUDIT_LOG "
        "ORDER BY ACTION_AT DESC"
    );

    if (!query.exec())
        return logs;

    while (query.next()) {
        AuditLog log;

        log.logId = query.value(0).toInt();
        log.userId = query.value(1).toInt();
        log.actionType = query.value(2).toString();
        log.entityName = query.value(3).toString();
        log.entityId = query.value(4).toInt();
        log.actionAt = query.value(5).toDateTime();
        log.details = query.value(6).toString();

        logs.append(log);
    }

    return logs;
}

QList<AuditLog> AuditRepository::findByUserId(int userId)
{
    QList<AuditLog> logs;

    if (!isDatabaseReady() || userId <= 0)
        return logs;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT LOG_ID, USER_ID, ACTION_TYPE, ENTITY_NAME, "
        "ENTITY_ID, ACTION_AT, DETAILS "
        "FROM AUDIT_LOG "
        "WHERE USER_ID = :userId "
        "ORDER BY ACTION_AT DESC"
    );

    query.bindValue(":userId", userId);

    if (!query.exec())
        return logs;

    while (query.next()) {
        AuditLog log;

        log.logId = query.value(0).toInt();
        log.userId = query.value(1).toInt();
        log.actionType = query.value(2).toString();
        log.entityName = query.value(3).toString();
        log.entityId = query.value(4).toInt();
        log.actionAt = query.value(5).toDateTime();
        log.details = query.value(6).toString();

        logs.append(log);
    }

    return logs;
}

QList<AuditLog> AuditRepository::findByEntity(
    const QString& entityName,
    int entityId)
{
    QList<AuditLog> logs;

    if (!isDatabaseReady() || entityName.isEmpty() || entityId <= 0)
        return logs;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT LOG_ID, USER_ID, ACTION_TYPE, ENTITY_NAME, "
        "ENTITY_ID, ACTION_AT, DETAILS "
        "FROM AUDIT_LOG "
        "WHERE ENTITY_NAME = :entityName "
        "AND ENTITY_ID = :entityId "
        "ORDER BY ACTION_AT DESC"
    );

    query.bindValue(":entityName", entityName);
    query.bindValue(":entityId", entityId);

    if (!query.exec())
        return logs;

    while (query.next()) {
        AuditLog log;

        log.logId = query.value(0).toInt();
        log.userId = query.value(1).toInt();
        log.actionType = query.value(2).toString();
        log.entityName = query.value(3).toString();
        log.entityId = query.value(4).toInt();
        log.actionAt = query.value(5).toDateTime();
        log.details = query.value(6).toString();

        logs.append(log);
    }

    return logs;
}

bool AuditRepository::recordAction(const AuditLog& log)
{
    if (!isDatabaseReady())
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "INSERT INTO AUDIT_LOG "
        "(LOG_ID, USER_ID, ACTION_TYPE, ENTITY_NAME, "
        "ENTITY_ID, ACTION_AT, DETAILS) "
        "VALUES "
        "(SEQ_AUDIT_LOG.NEXTVAL, :userId, :actionType, "
        ":entityName, :entityId, SYSTIMESTAMP, :details)"
    );

    query.bindValue(
        ":userId",
        log.userId > 0 ? QVariant(log.userId) : QVariant(QVariant::Int)
    );

    query.bindValue(":actionType", log.actionType);
    query.bindValue(":entityName", log.entityName);

    query.bindValue(
        ":entityId",
        log.entityId > 0 ? QVariant(log.entityId) : QVariant(QVariant::Int)
    );

    query.bindValue(
        ":details",
        log.details.isEmpty()
            ? QVariant(QVariant::String)
            : QVariant(log.details)
    );

    return query.exec();
}

