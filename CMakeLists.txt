
cmake_minimum_required(VERSION 3.21)
project(RESQ360 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

qt_add_executable(RESQ360
    src/main.cpp

    # Application
    src/app/MainWindow.h
    src/app/MainWindow.cpp

    # Database
    src/core/database/DatabaseManager.h
    src/core/database/DatabaseManager.cpp

    # Repositories communs
    src/core/repositories/BaseRepository.h

    src/core/repositories/UserRepository.h
    src/core/repositories/UserRepository.cpp

    src/core/repositories/RoleRepository.h
    src/core/repositories/RoleRepository.cpp

    src/core/repositories/AuditRepository.h
    src/core/repositories/AuditRepository.cpp

    # Security
    src/core/security/Session.h
    src/core/security/Session.cpp

    # Modules
    src/modules/ModulePage.h
    src/modules/ModulePage.cpp
)

target_link_libraries(RESQ360 PRIVATE
    Qt6::Widgets
    Qt6::Sql
)

# Le pilote QOCI doit être disponible dans l'installation Qt utilisée.
# Voir README.md pour la configuration Oracle XE / Oracle Instant Client.
