#pragma once
#include <QWidget>
#include <QString>

class QLabel;

class ModulePage : public QWidget
{
    Q_OBJECT
public:
    explicit ModulePage(const QString& title, const QString& description,
                        QWidget *parent = nullptr);
};
