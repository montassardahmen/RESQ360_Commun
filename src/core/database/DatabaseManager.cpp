#include "DatabaseManager.h"
#include <QSqlError>
#include <QSqlQuery>
#include <QProcessEnvironment>

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager manager;
    return manager;
}

bool DatabaseManager::connectFromEnvironment()
{
    if (m_db.isOpen())
        return true;

    const auto env = QProcessEnvironment::systemEnvironment();

    const QString host = env.value("RESQ_DB_HOST", "127.0.0.1");
    const QString port = env.value("RESQ_DB_PORT", "1521");
    const QString service = env.value("RESQ_DB_SERVICE", "xe");
    const QString user = env.value("RESQ_DB_USER", "RESQ360");
    const QString password = env.value("RESQ_DB_PASSWORD");

    if (!QSqlDatabase::isDriverAvailable("QOCI")) {
        m_lastError = "Pilote Qt QOCI indisponible. Installer/configurer le pilote Oracle pour Qt.";
        return false;
    }
    if (password.isEmpty()) {
        m_lastError = "Variable RESQ_DB_PASSWORD absente. Définissez-la localement sans la commiter.";
        return false;
    }

    if (QSqlDatabase::contains("resq360_connection"))
        m_db = QSqlDatabase::database("resq360_connection");
    else
        m_db = QSqlDatabase::addDatabase("QOCI", "resq360_connection");

    m_db.setHostName(host);
    m_db.setPort(port.toInt());
    m_db.setDatabaseName(
        QString("(DESCRIPTION=(ADDRESS=(PROTOCOL=TCP)(HOST=%1)(PORT=%2))"
                "(CONNECT_DATA=(SERVICE_NAME=%3)))")
            .arg(host)
            .arg(port)
            .arg(service)
        );
    m_db.setUserName(user);
    m_db.setPassword(password);

    if (!m_db.open()) {
        m_lastError = m_db.lastError().text();
        return false;
    }
    m_lastError.clear();
    return true;
}

bool DatabaseManager::isOpen() const { return m_db.isOpen(); }
QString DatabaseManager::lastError() const { return m_lastError; }
QSqlDatabase DatabaseManager::database() const { return m_db; }

void DatabaseManager::close()
{
    if (m_db.isOpen())
        m_db.close();
}
