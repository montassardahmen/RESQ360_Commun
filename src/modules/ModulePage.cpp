#include "ModulePage.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QFont>

ModulePage::ModulePage(const QString& title, const QString& description, QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    auto *heading = new QLabel(title, this);
    QFont font = heading->font();
    font.setPointSize(18);
    font.setBold(true);
    heading->setFont(font);

    auto *body = new QLabel(description, this);
    body->setWordWrap(true);
    body->setStyleSheet("color:#536273;");

    layout->addWidget(heading);
    layout->addWidget(body);
    layout->addStretch();
}
