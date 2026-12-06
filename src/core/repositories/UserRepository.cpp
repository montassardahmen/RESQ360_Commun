
#include "UserRepository.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

QList<User> UserRepository::findAll()
{
    QList<User> users;

    if (!isDatabaseReady())
        return users;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT USER_ID, ROLE_ID, USERNAME, PASSWORD_HASH, "
        "FULL_NAME, EMAIL, IS_ACTIVE, "
        "TO_CHAR(CREATED_AT, 'YYYY-MM-DD HH24:MI:SS') "
        "FROM APP_USER "
        "ORDER BY USER_ID"
    );

    if (!query.exec())
        return users;

    while (query.next()) {
        User user;

        user.userId = query.value(0).toInt();
        user.roleId = query.value(1).toInt();
        user.username = query.value(2).toString();
        user.passwordHash = query.value(3).toString();
        user.fullName = query.value(4).toString();
        user.email = query.value(5).toString();
        user.isActive = query.value(6).toInt() == 1;
        user.createdAt = query.value(7).toString();

        users.append(user);
    }

    return users;
}

User UserRepository::findById(int userId)
{
    User user;

    if (!isDatabaseReady())
        return user;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT USER_ID, ROLE_ID, USERNAME, PASSWORD_HASH, "
        "FULL_NAME, EMAIL, IS_ACTIVE, "
        "TO_CHAR(CREATED_AT, 'YYYY-MM-DD HH24:MI:SS') "
        "FROM APP_USER WHERE USER_ID = :userId"
    );

    query.bindValue(":userId", userId);

    if (!query.exec() || !query.next())
        return user;

    user.userId = query.value(0).toInt();
    user.roleId = query.value(1).toInt();
    user.username = query.value(2).toString();
    user.passwordHash = query.value(3).toString();
    user.fullName = query.value(4).toString();
    user.email = query.value(5).toString();
    user.isActive = query.value(6).toInt() == 1;
    user.createdAt = query.value(7).toString();

    return user;
}

User UserRepository::findByUsername(const QString& username)
{
    User user;

    if (!isDatabaseReady())
        return user;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT USER_ID, ROLE_ID, USERNAME, PASSWORD_HASH, "
        "FULL_NAME, EMAIL, IS_ACTIVE, "
        "TO_CHAR(CREATED_AT, 'YYYY-MM-DD HH24:MI:SS') "
        "FROM APP_USER WHERE USERNAME = :username"
    );

    query.bindValue(":username", username);

    if (!query.exec() || !query.next())
        return user;

    user.userId = query.value(0).toInt();
    user.roleId = query.value(1).toInt();
    user.username = query.value(2).toString();
    user.passwordHash = query.value(3).toString();
    user.fullName = query.value(4).toString();
    user.email = query.value(5).toString();
    user.isActive = query.value(6).toInt() == 1;
    user.createdAt = query.value(7).toString();

    return user;
}

bool UserRepository::usernameExists(const QString& username)
{
    if (!isDatabaseReady())
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT COUNT(*) FROM APP_USER "
        "WHERE USERNAME = :username"
    );

    query.bindValue(":username", username);

    return query.exec() && query.next() && query.value(0).toInt() > 0;
}

bool UserRepository::emailExists(const QString& email)
{
    if (!isDatabaseReady())
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "SELECT COUNT(*) FROM APP_USER "
        "WHERE EMAIL = :email"
    );

    query.bindValue(":email", email);

    return query.exec() && query.next() && query.value(0).toInt() > 0;
}

bool UserRepository::create(const User& user)
{
    if (!isDatabaseReady())
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "INSERT INTO APP_USER "
        "(USER_ID, ROLE_ID, USERNAME, PASSWORD_HASH, "
        "FULL_NAME, EMAIL, IS_ACTIVE, CREATED_AT) "
        "VALUES "
        "(SEQ_APP_USER.NEXTVAL, :roleId, :username, :passwordHash, "
        ":fullName, :email, :isActive, SYSTIMESTAMP)"
    );

    query.bindValue(":roleId", user.roleId);
    query.bindValue(":username", user.username);
    query.bindValue(":passwordHash", user.passwordHash);
    query.bindValue(":fullName", user.fullName);
    query.bindValue(":email", user.email.isEmpty()
                                  ? QVariant(QVariant::String)
                                  : QVariant(user.email));
    query.bindValue(":isActive", user.isActive ? 1 : 0);

    return query.exec();
}

bool UserRepository::update(const User& user)
{
    if (!isDatabaseReady() || user.userId <= 0)
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "UPDATE APP_USER SET "
        "ROLE_ID = :roleId, "
        "USERNAME = :username, "
        "FULL_NAME = :fullName, "
        "EMAIL = :email, "
        "IS_ACTIVE = :isActive "
        "WHERE USER_ID = :userId"
    );

    query.bindValue(":roleId", user.roleId);
    query.bindValue(":username", user.username);
    query.bindValue(":fullName", user.fullName);
    query.bindValue(":email", user.email.isEmpty()
                                  ? QVariant(QVariant::String)
                                  : QVariant(user.email));
    query.bindValue(":isActive", user.isActive ? 1 : 0);
    query.bindValue(":userId", user.userId);

    return query.exec();
}

bool UserRepository::deactivate(int userId)
{
    if (!isDatabaseReady() || userId <= 0)
        return false;

    QSqlQuery query = createQuery();

    query.prepare(
        "UPDATE APP_USER "
        "SET IS_ACTIVE = 0 "
        "WHERE USER_ID = :userId"
    );

    query.bindValue(":userId", userId);

    return query.exec();
}
