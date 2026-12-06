
#pragma once

#include "BaseRepository.h"

#include <QVariant>
#include <QString>
#include <QList>

struct User
{
    int userId = 0;
    int roleId = 0;

    QString username;
    QString passwordHash;
    QString fullName;
    QString email;

    bool isActive = true;
    QString createdAt;
};

class UserRepository : public BaseRepository
{
public:
    UserRepository() = default;

    QList<User> findAll();

    User findById(int userId);

    User findByUsername(const QString& username);

    bool usernameExists(const QString& username);

    bool emailExists(const QString& email);

    bool create(const User& user);

    bool update(const User& user);

    bool deactivate(int userId);
};
