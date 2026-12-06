#pragma once
#include <QString>

struct Session
{
    int userId = -1;
    QString username;
    QString fullName;
    QString roleName;
    bool authenticated = false;
};
