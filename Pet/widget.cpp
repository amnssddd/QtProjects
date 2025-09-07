#include "widget.h"
#include "ui_widget.h"
#include <QPainter>  //绘图
#include <QPixmap>   //图片

Widget::Widget(QWidget *parent)
    : QWidget(parent),timer(new QTimer(this))
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    this->setWindowFlag(Qt::FramelessWindowHint);  //去除窗口边框

    this->setAttribute(Qt::WA_TranslucentBackground);  //背景透明

    //监听时间信号
    connect(timer,&QTimer::timeout,[=](){
        static int index = 0;  //记录显示动作的当前图片索引
        auto paths = this->action_map.value(this->cur_role_act); //接收素材的所有路径位置
        this->cur_role_pix = paths[index++%paths.size()];  //%paths.size()防止越界
        //paintEvent();   不允许直接调用该函数
        this->update();  //update()调用paintEvent()函数,将窗口重新绘制
    });

    loadRoleActRes();

    showActAnimation(RoleAct::SayHello);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::showActAnimation(RoleAct k)
{
    timer->stop();  //将原有定时器停止，便于切换动作

    this->cur_role_act = k;  //记录当前动作是什么

    timer->start(60);  //每隔60ms切换一张图片
}

void Widget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    QPixmap pix;
    pix.load(this->cur_role_pix.toLocalFile());  //将URL转换成本地路径

    painter.drawPixmap(0,0,pix);

}

void Widget::loadRoleActRes()
{
    //将文件映射
    auto addRes=[this](RoleAct k,QString path,int count)   //类型，图片路径，图片数量
    {
        //将文件全部存入QList里面
        QList<QUrl> paths;
        char buf[260];
        for(int i = 0;i < count; i++)
        {
            memset(buf, 0, sizeof(buf));  //初始化buf数组，将里面数据全部清0
            sprintf(buf,path.toStdString().c_str(),i); //格式化
            paths.append(QUrl::fromLocalFile(buf));    //将本地文件转为QUrl类型
        }
        action_map.insert(k,paths);
    };

    //调用λ表达式把对应参数传入
    addRes(RoleAct::SayHello,":/sayHello/img/sayHello/sayHello_%d.png",28);
    addRes(RoleAct::Swing,":/swing/img/swing/swing_%d.png",33);
    addRes(RoleAct::Sleep,":/sleep/img/sleep/sleep_%d.png",25);
}
