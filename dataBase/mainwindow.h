#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

#include <QTableWidgetItem> //表格正文内容

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_insertBtn_clicked();

    void on_delBtn_clicked();

    void on_revBtn_clicked();

    void on_queryBtn_clicked();

private:
    Ui::MainWindow *ui;

    QSqlDatabase db;
};
#endif // MAINWINDOW_H
