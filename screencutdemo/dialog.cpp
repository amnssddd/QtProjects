#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);

    ui->label_2->setPixmap(QPixmap(":/pic.png").scaled(200,300));
    ui->label_2->setScaledContents(true);

}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::on_cut_Btn_clicked()
{
    this->setWindowOpacity(0);  //点击时将窗口透明度设置为0，即变相隐藏窗口

    m_dialog.showFullScreen();

    this->setWindowOpacity(1);
}

