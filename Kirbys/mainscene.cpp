#include "mainscene.h"
#include "ui_mainscene.h"

#include <QIcon>
#include <QPixmap>
#include <QPainter>
#include <QCursor>
#include <QMetaEnum>
#include <QElapsedTimer>

MainScene::MainScene(QWidget *parent)
    : QWidget(parent),timer(new QTimer(this))
    , ui(new Ui::MainScene),menu(new QMenu(this))
{
    ui->setupUi(this);

    //设置标题
    this->setWindowTitle("Star Kirbys v_1.0");

    //设置图标
    this->setWindowIcon(QIcon(":res/Kirbys.png"));

    //去除窗口边框
    this->setWindowFlag(Qt::FramelessWindowHint);

    //背景透明
    this->setAttribute(Qt::WA_TranslucentBackground);

    //创建一个宠物对象
    this->m_pet = new Pet;

    //connect(m_pet,&Pet::testsend,this,&MainScene::testRec);

    //将宠物置于窗口
    this->m_pet->setParent(this);

    //设置窗口大小
    this->setFixedSize(this->m_pet->width(),this->m_pet->height());

    //设置窗口顶层 （即卡比一直在屏幕上，不会因点别的窗口而消失）
    this->setWindowFlags(this->windowFlags() | Qt::WindowStaysOnTopHint); //获取所有窗口后将卡比置于所有窗口顶层

    //启动卡比出现的定时器
    this->m_pet->appearing();

    //监听出场动画切图的信号
    connect(this->m_pet,&Pet::changePix,[=](){
        update();   //手动调用绘图事件
    });
    /************  出入动画分界线   ************/
    // this->m_pet->exiting();  //退出动画

    // //监听出场动画切图的信号
    // connect(this->m_pet,&Pet::changePix,[=](){
    //     update();   //手动调用绘图事件
    // });

    //监听计时器信号
    connect(timer,&QTimer::timeout,[=](){
        imageState = true;
        static int index = 1;   //记录显示动作的当前图片索引
        auto paths = this->action_map.value(this->cur_role_act);  //接收素材的所有路径位置
        this->cur_role_pix = paths[index++ % paths.size()];   //%path.szie() 防止越界
        //paintEvent();   不允许直接调用该函数
        this->update();   //updatea()调用paintEvent()函数，将窗口重新绘制
    });

    //监听拖拽宠物的信号
    connect(this->m_pet,&Pet::moving,[=](QPoint point){
        this->move(point);

        m_Auto_Pos = point;
    });

    //pixm = m_pet->m_Appear_Pix;

    initMenu();

    loadRoleActRes();

    //showActAnimation(RoleAct::roll);
}

MainScene::~MainScene()
{
    delete ui;
}

void MainScene::showActAnimation(RoleAct k)
{

    timer->stop(); //将原有计时器停止，便于切换动作

    this->cur_role_act = k;  //记录当前是什么动作

    timer->start(60);   //每隔60ms切换一张图片
}

void MainScene::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    QPixmap pix;

    pix.load(this->cur_role_pix.toLocalFile());   //将URL路径转换为本地文件

    // painter.drawPixmap(0,0,pixm);

    if(imageState == false)
        painter.drawPixmap(0,0,m_pet->m_Appear_Pix);  //入场动画

    else if (exitState == true && imageState == true)
        painter.drawPixmap(0,0,m_pet->m_Exit_Pix);    //出场动画

    else if(imageState == true)
        painter.drawPixmap(0,0,pix);                  //其它动作
}

void MainScene::contextMenuEvent(QContextMenuEvent *event)
{
    this->menu->popup(QCursor::pos());  //鼠标位置弹出菜单
}

void MainScene::loadRoleActRes()
{
    //将文件映射
    auto addRes = [this](RoleAct k, QString path, int count)    //动作 图片路径 图片数量
    {
        //将文件全部存入QList里面
        QList<QUrl> paths;
        char arr[260];
        for(int i = 1; i <= count; i++)
        {
            memset(arr, 0, sizeof(arr));  //初始化arr数组，将数组清零
            sprintf_s(arr,path.toStdString().c_str(),i);   //格式化 把图片路径写入arr中
            paths.append(QUrl::fromLocalFile(arr));
        }
        //加载完成后插入到path里面
        action_map.insert(k,paths);
        update();
    };

    //传入对应参数
    addRes(RoleAct::dance,":/dance/res/dance/dance_%d.png",20);
    addRes(RoleAct::eat,":/eat/res/eat/eat_%d.png",19);
    addRes(RoleAct::play,":/play/res/play/play_%d.png",20);
    addRes(RoleAct::query,":/query/res/query/query_%d.png",20);
    addRes(RoleAct::roll,":/roll/res/roll/roll_%d.png",40);
    addRes(RoleAct::sleep,":/sleep/res/sleep/sleep_%d.png",39);
}

//右键菜单
void MainScene::initMenu()
{
    menu->addAction("dance");
    menu->addAction("eat");
    menu->addAction("play");
    menu->addAction("query");
    menu->addAction("roll");
    menu->addAction("sleep");

    QAction* act = new QAction("exit");
    connect(act,&QAction::triggered,[this](){
        if(imageState == true)
            exitState = true;
        //exit(0);  //退出线程
    });

    menu->addAction(act);

    connect(this->menu,&QMenu::triggered,this,&MainScene::onMenuTriggered);  //信号连接
}

void MainScene::onMenuTriggered(QAction *action)
{
    QMetaEnum me = QMetaEnum::fromType<RoleAct>(); //转换成枚举类型

    bool ok;
    int k = me.keyToValue(action->text().toStdString().c_str(),&ok);

    if(!ok)
        return;

    showActAnimation(static_cast<RoleAct>(k));  //强制类型转换
}

/*void MainScene::testRec()
{
    pixm = m_pet->m_Appear_Pix;
    update();
}*/
