#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //设置表格列数
    ui->tableWidget->setColumnCount(3);

    //设置列宽
    ui->tableWidget->setColumnWidth(0,180);
    ui->tableWidget->setColumnWidth(1,180);
    ui->tableWidget->setColumnWidth(2,180);

    //设置表格字段名
    ui->tableWidget->setHorizontalHeaderLabels(QStringList()<<"书名"<<"作者"<<"价格");

    //设置表格函数
    ui->tableWidget->setRowCount(10);

    //连接数据库
    db = QSqlDatabase::addDatabase("QODBC");
    db.setHostName("127.0.0.1");
    db.setPort(3307);
    db.setDatabaseName("database");
    db.setUserName("root");
    db.setPassword("123456");

    /*弹窗显示是否连接成功
    bool ok = db.open();
    if (ok){
        QMessageBox::information(this, "infor", "success");
    }
    else {
        QMessageBox::information(this, "infor", "open failed");
        qDebug()<<"error open database because"<<db.lastError().text();
    }
    */

    //打开数据库
    bool ret = db.open();
    if(!ret)
    {
        qDebug()<<"打开数据库失败，失败的原因："<<db.lastError().text();
        return;
    }

    //新建一个表格
    QSqlQuery query(db);
    ret = query.exec("create table if not exists booktable (name text,author text,price float);");
    if(!ret)
    {
        qDebug()<<"新建书籍表格失败，失败的原因："<<db.lastError().text();
        return;
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

//插入书籍信息
void MainWindow::on_insertBtn_clicked()
{
    bool ret;
    //获取输入的书籍信息
    QString name = ui->namele->text();
    QString author = ui->authorle->text();
    QString price = ui->pricele->text();

    //拼接得到插入语句
    QString cmd = QString("insert into booktable values ('%1','%2',  %3);").arg(name).arg(author).arg(price);

    //执行插入语句
    QSqlQuery query(db);
    ret = query.exec(cmd);
    if(!ret)
    {
        qDebug()<<"插入书籍信息失败，失败的原因："<<db.lastError().text();
        return;
    }
    ui->namele->clear();
    ui->authorle->clear();
    ui->pricele->clear();
}

//删除书籍信息
void MainWindow::on_delBtn_clicked()
{
    bool ret;
    //获取要删除的书籍名字
    QString delname = ui->delnamele->text();

    //拼接得到插入语句
    QString cmd = QString("delete from booktable where name='%1';").arg(delname);

    //执行删除语句
    QSqlQuery query(db);
    ret = query.exec(cmd);
    if(!ret)
    {
        qDebug()<<"删除书籍信息失败，失败的原因："<<db.lastError().text();
        return;
    }
    ui->delnamele->clear();
}

//修改书籍信息
void MainWindow::on_revBtn_clicked()
{
    bool ret;
    //获取要旧的的书籍名字
    QString oldname = ui->oldnamele->text();

    //获取新的价格
    QString newprice = ui->newpricele->text();
    /*
    bool ok;
    float newprice = ui->newpricele->text().toFloat(&ok);
    if (!ok)
    {
        QMessageBox::information(this, "Error!", "输入的价格无效");
        return;
    }
    */

    //拼接得到修改语句
    QString cmd = QString("update booktable set price=%1 where name ='%2';").arg(newprice).arg(oldname);

    //执行修改语句
    QSqlQuery query(db);
    ret = query.exec(cmd);
    if(!ret)
    {
        qDebug()<<"修改书籍信息失败，失败的原因："<<db.lastError().text();
        return;
    }
    ui->oldnamele->clear();
    ui->newpricele->clear();
}

//查询书籍信息
void MainWindow::on_queryBtn_clicked()
{
    bool ret;
    int i=0,j;
    QSqlQuery query(db);
    ret = query.exec("select * from booktable;");
    if(!ret)
    {
        qDebug()<<"查询书籍信息失败，失败的原因："<<db.lastError().text();
        return;
    }

    //获取查询结果
    /*
        next方法：如果查询结果遍历完毕，返回假
        value方法：通过字段索引号，得到字段信息
        QVariant类是QT中万能类型
            QVariant可以通过toxxx方法，转换成生活中常见的类型
            QVariant可以通过构造函数，把生活中常见的类型，转换成QVariant类
    */

    //把表格列表框清空，便于表格更新
    ui->tableWidget->clear();  //会把表格字段名一同清空
    //设置表格字段名
    ui->tableWidget->setHorizontalHeaderLabels(QStringList()<<"书名"<<"作者"<<"价格");

    while(query.next())
    {
        //打印查询结果
        //qDebug()<<"书名："<<query.value(0).toString();
        //qDebug()<<"作者："<<query.value(1).toString();
        //qDebug()<<"价格："<<query.value(2).toFloat();

        //把查询结果在表格列表框中显示出来
        for(j=0; j<3; j++)
        {
            QString str = query.value(j).toString();
            QTableWidgetItem *item = new QTableWidgetItem(str);
            ui->tableWidget->setItem(i,j,item);
        }
        i++;
    }
}

