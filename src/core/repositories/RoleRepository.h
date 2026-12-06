
#pragma once

#include "BaseRepository.h"

#include <QList>
#include <QString>

struct Role
{
    int roleId = 0;
    QString roleName;
    QString description;
};

class RoleRepository : public BaseRepository
{
public:
    RoleRepository() = default;

    QList<Role> findAll();

    Role findById(int roleId);

    Role findByName(const QString& roleName);

    bool roleExists(const QString& roleName);

    bool create(const Role& role);

    bool update(const Role& role);

    bool remove(int roleId);
};
