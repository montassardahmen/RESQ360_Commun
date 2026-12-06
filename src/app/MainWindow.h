#pragma once
#include <QMainWindow>

class QStackedWidget;
class QListWidget;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QStackedWidget *m_pages = nullptr;
    QListWidget *m_navigation = nullptr;
    QLabel *m_dbStatus = nullptr;
    void buildUi();
    void addPage(const QString& navTitle, const QString& pageTitle, const QString& description);
};
