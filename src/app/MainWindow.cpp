#include "MainWindow.h"
#include "../modules/ModulePage.h"
#include "../core/database/DatabaseManager.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QListWidget>
#include <QStackedWidget>
#include <QLabel>
#include <QFrame>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Construction de l'interface
    buildUi();

    // Test de connexion et de lecture Oracle
    if (DatabaseManager::instance().isOpen()) {

        QSqlQuery query(DatabaseManager::instance().database());

        if (query.exec("SELECT COUNT(*) FROM USER_TABLES")) {

            if (query.next()) {
                qDebug() << "Connexion Oracle OK !";
                qDebug() << "Nombre de tables RESQ360 :"
                         << query.value(0).toInt();
            }

        } else {
            qDebug() << "Erreur test SQL :"
                     << query.lastError().text();
        }

    } else {
        qDebug() << "Oracle non connecté :"
                 << DatabaseManager::instance().lastError();
    }

    setWindowTitle("RESQ 360 — Smart Emergency & Disaster Management");
    resize(1280, 800);
}

void MainWindow::buildUi()
{
    // Conteneur principal
    auto *central = new QWidget(this);
    auto *root = new QHBoxLayout(central);

    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // =========================
    // BARRE LATÉRALE
    // =========================

    auto *sidebar = new QWidget(central);
    sidebar->setFixedWidth(255);
    sidebar->setStyleSheet(
        "background:#14263D;"
        "color:white;"
        );

    auto *sideLayout = new QVBoxLayout(sidebar);

    // Logo / Nom application
    auto *brand = new QLabel("RESQ 360", sidebar);

    brand->setStyleSheet(
        "font-size:24px;"
        "font-weight:700;"
        "padding:18px;"
        "color:white;"
        );

    sideLayout->addWidget(brand);

    // Navigation
    m_navigation = new QListWidget(sidebar);

    m_navigation->setStyleSheet(
        "QListWidget{"
        "background:transparent;"
        "border:0;"
        "color:#E8EEF5;"
        "font-size:14px;"
        "}"
        "QListWidget::item{"
        "padding:13px 12px;"
        "border-radius:6px;"
        "}"
        "QListWidget::item:selected{"
        "background:#2463A6;"
        "color:white;"
        "}"
        );

    sideLayout->addWidget(m_navigation);
    sideLayout->addStretch();

    // =========================
    // ZONE PRINCIPALE
    // =========================

    auto *content = new QWidget(central);

    content->setStyleSheet(
        "background:#F4F7FB;"
        );

    auto *contentLayout = new QVBoxLayout(content);

    contentLayout->setContentsMargins(24, 20, 24, 20);

    // Barre supérieure
    auto *top = new QHBoxLayout();

    auto *title = new QLabel(
        "Centre de coordination",
        content
        );

    title->setStyleSheet(
        "font-size:22px;"
        "font-weight:700;"
        "color:#172B45;"
        );

    // Statut Oracle
    m_dbStatus = new QLabel(content);

    if (DatabaseManager::instance().isOpen()) {

        m_dbStatus->setText("● Oracle XE connecté");

        m_dbStatus->setStyleSheet(
            "color:#16834A;"
            "font-weight:600;"
            );

    } else {

        m_dbStatus->setText("● Oracle XE non connecté");

        m_dbStatus->setStyleSheet(
            "color:#B7791F;"
            "font-weight:600;"
            );

        m_dbStatus->setToolTip(
            DatabaseManager::instance().lastError()
            );
    }

    top->addWidget(title);
    top->addStretch();
    top->addWidget(m_dbStatus);

    contentLayout->addLayout(top);

    // =========================
    // PAGES DES MODULES
    // =========================

    m_pages = new QStackedWidget(content);

    contentLayout->addWidget(m_pages);

    // Assemblage de l'interface
    root->addWidget(sidebar);
    root->addWidget(content, 1);

    setCentralWidget(central);

    // =========================
    // MODULES RESQ 360
    // =========================

    addPage(
        "Tableau de bord",
        "Bienvenue dans RESQ 360",
        "Socle commun de coordination. Les cinq modules "
        "seront intégrés ici. Les écrans métier et "
        "l'authentification restent à compléter."
        );

    addPage(
        "1 — Incidents & risques",
        "Module 1 — Incident & Risk Intelligence",
        "Responsable : Zaid Nasri. Recherche avancée, "
        "qualification des incidents, zones à risque et alertes."
        );

    addPage(
        "2 — Flotte & logistique",
        "Module 2 — Fleet & Logistics",
        "Responsable : Mohamed Jarraya. QR codes, véhicules, "
        "positions, équipements, stocks et maintenance."
        );

    addPage(
        "3 — Ressources humaines",
        "Module 3 — Human Resources & Team Intelligence",
        "Responsable : Mariem Ben Taleb Mohamed. Historique "
        "du personnel, équipes, compétences, certifications "
        "et horaires."
        );

    addPage(
        "4 — Médical & abris",
        "Module 4 — Medical & Safe Facilities",
        "Responsable : Rayen Abassi. Filtrage des hôpitaux, "
        "spécialités, capacités et abris."
        );

    addPage(
        "5 — Missions",
        "Module 5 — Mission Command & Optimization",
        "Responsable : Montassar Dahmen. Statistiques, "
        "planification, affectations, suivi et optimisation "
        "des missions."
        );

    // Navigation entre les pages
    connect(
        m_navigation,
        &QListWidget::currentRowChanged,
        m_pages,
        &QStackedWidget::setCurrentIndex
        );

    // Page initiale
    m_navigation->setCurrentRow(0);
}

// =========================
// AJOUT D'UNE PAGE
// =========================

void MainWindow::addPage(
    const QString& navTitle,
    const QString& pageTitle,
    const QString& description
    )
{
    m_navigation->addItem(navTitle);

    m_pages->addWidget(
        new ModulePage(
            pageTitle,
            description,
            m_pages
            )
        );
}