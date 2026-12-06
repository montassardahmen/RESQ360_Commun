
#include "RoleRepository.h"

#include <QSqlQuery>
#include <QVariant>

QList<Role> RoleRepository::findAll()
{
    QList<Role> roles;

    if (!isDatabaseReady())
        return roles;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT ROLE_ID, ROLE_NAME, DESCRIPTION "
        "FROM ROLE ORDER BY ROLE_ID"
    );

    if (!query.exec())
        return roles;

    while (query.next()) {
        Role role;
        role.roleId = query.value(0).toInt();
        role.roleName = query.value(1).toString();
        role.description = query.value(2).toString();

        roles.append(role);
    }

    return roles;
}

Role RoleRepository::findById(int roleId)
{
    Role role;

    if (!isDatabaseReady())
        return role;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT ROLE_ID, ROLE_NAME, DESCRIPTION "
        "FROM ROLE WHERE ROLE_ID = :roleId"
    );

    query.bindValue(":roleId", roleId);

    if (!query.exec() || !query.next())
        return role;

    role.roleId = query.value(0).toInt();
    role.roleName = query.value(1).toString();
    role.description = query.value(2).toString();

    return role;
}

Role RoleRepository::findByName(const QString& roleName)
{
    Role role;

    if (!isDatabaseReady())
        return role;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT ROLE_ID, ROLE_NAME, DESCRIPTION "
        "FROM ROLE WHERE ROLE_NAME = :roleName"
    );

    query.bindValue(":roleName", roleName);

    if (!query.exec() || !query.next())
        return role;

    role.roleId = query.value(0).toInt();
    role.roleName = query.value(1).toString();
    role.description = query.value(2).toString();

    return role;
}

bool RoleRepository::roleExists(const QString& roleName)
{
    if (!isDatabaseReady())
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT COUNT(*) FROM ROLE "
        "WHERE ROLE_NAME = :roleName"
    );

    query.bindValue(":roleName", roleName);

    return query.exec() && query.next()
           && query.value(0).toInt() > 0;
}

bool RoleRepository::create(const Role& role)
{
    if (!isDatabaseReady())
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "INSERT INTO ROLE (ROLE_ID, ROLE_NAME, DESCRIPTION) "
        "VALUES (SEQ_ROLE.NEXTVAL, :roleName, :description)"
    );

    query.bindValue(":roleName", role.roleName);
    query.bindValue(
        ":description",
        role.description.isEmpty()
            ? QVariant(QVariant::String)
            : QVariant(role.description)
    );

    return query.exec();
}

bool RoleRepository::update(const Role& role)
{
    if (!isDatabaseReady() || role.roleId <= 0)
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "UPDATE ROLE SET "
        "ROLE_NAME = :roleName, "
        "DESCRIPTION = :description "
        "WHERE ROLE_ID = :roleId"
    );

    query.bindValue(":roleName", role.roleName);
    query.bindValue(
        ":description",
        role.description.isEmpty()
            ? QVariant(QVariant::String)
            : QVariant(role.description)
    );
    query.bindValue(":roleId", role.roleId);

    return query.exec();
}

bool RoleRepository::remove(int roleId)
{
    if (!isDatabaseReady() || roleId <= 0)
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "DELETE FROM ROLE WHERE ROLE_ID = :roleId"
    );

    query.bindValue(":roleId", roleId);

    return query.exec();
}
