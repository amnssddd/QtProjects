#include "widget.h"
#include "ui_widget.h"

#include <QProcess>
#include <QMessageBox>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    this->setWindowTitle("简易的命令处理器窗口");

    //连接信号与槽  谁发出信号 发出什么信号 谁处理信号 怎么处理（三种方式）
    connect(ui->lineEdit,SIGNAL(returnPressed()),this,SLOT(on_btnCmd_clicked()));  //回车键作为信号

    connect(ui->btnClose,&QPushButton::clicked,this,&Widget::btnClose_clicked);

    connect(ui->btnMes,&QPushButton::clicked,[this](){
        QMessageBox::information(this,"你以为是预览吧","你以为我不想写，我tm不会啊");
    });
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_btnCmd_clicked()
{
    //获取lineEdit数据
    QString program = ui->lineEdit->text();
    //创建Process对象
    QProcess *myProcess = new QProcess(this);
    myProcess->start(program);
}

void Widget::btnClose_clicked()
{
    this->close();
}

