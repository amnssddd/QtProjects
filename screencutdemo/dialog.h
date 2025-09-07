#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QPixmap>
#include <QLabel>
#include <QVBoxLayout>
#include <mydialog.h>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class Dialog;
}
QT_END_NAMESPACE

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private:
    MyDialog m_dialog;

private slots:
    void on_cut_Btn_clicked();

private:
    Ui::Dialog *ui;
};
#endif // DIALOG_H
