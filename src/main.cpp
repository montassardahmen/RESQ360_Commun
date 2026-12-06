
#include <QApplication>
#include <QSqlDatabase>
#include <QDebug>

#include "app/MainWindow.h"
#include "core/database/DatabaseManager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Informations de l'application
    QApplication::setApplicationName("RESQ 360");
    QApplication::setOrganizationName("RESQ360");

    // Vérification des pilotes SQL
    qDebug() << "Pilotes SQL disponibles :"
             << QSqlDatabase::drivers();

    qDebug() << "QOCI disponible :"
             << QSqlDatabase::isDriverAvailable("QOCI");

    // Connexion à Oracle XE
    bool connected =
        DatabaseManager::instance().connectFromEnvironment();

    if (connected) {
        qDebug() << "Connexion Oracle XE réussie !";
    } else {
        qDebug() << "ERREUR ORACLE :"
                 << DatabaseManager::instance().lastError();
    }

    // Affichage de la fenêtre principale
    MainWindow window;
    window.show();

    return app.exec();
}
