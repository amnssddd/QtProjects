#include "mainwindow.h"
#include "ui_mainwindow.h"

//#include <QPainter>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , characterLabel(new QLabel(this))
    , timer(new QTimer(this))
    , animationTimer(new QTimer(this))
    , isWPressed(false), isAPressed(false), isSPressed(false), isDPressed(false), isShiftPressed(false)
    , xPos(30), yPos(120)
    , currentAnimationFrame(0)
    , currentAnimationDirection("")
{
    ui->setupUi(this);
    this->setWindowTitle("A Simple 2D Demo");
    this->setFixedSize(600,600);

    // 加载动画图片
    for (int i = 0; i < 4; ++i) {
        upImages[i] = new QPixmap(":/res/up" + QString::number(i) + ".png");
        downImages[i] = new QPixmap(":/res/down" + QString::number(i) + ".png");
        leftImages[i] = new QPixmap(":/res/left" + QString::number(i) + ".png");
        rightImages[i] = new QPixmap(":/res/right" + QString::number(i) + ".png");
    }

    characterLabel->setFixedSize(32, 32);  // 根据图片大小设置
    characterLabel->setAlignment(Qt::AlignCenter);
    characterLabel->setPixmap(*downImages[0]);  // 设置初始图像
    characterLabel->move(xPos, yPos);  // 设置初始位置

    //连接信号与槽
    connect(timer,&QTimer::timeout,this,&MainWindow::updateGame);
    timer->start(60);

    connect(animationTimer, &QTimer::timeout, this, &MainWindow::showAnimation);
}

MainWindow::~MainWindow()
{
    //清理动态分配的资源，如UI对象和图片
    delete ui;
    for (int i = 0; i < 4; ++i) {
        delete upImages[i];
        delete downImages[i];
        delete leftImages[i];
        delete rightImages[i];
    }
}

void MainWindow::updateGame()
{
    //根据按键状态更新位置
    if(!isShiftPressed)
    {
        if(isWPressed) yPos-=10;
        if(isAPressed) xPos-=10;
        if(isSPressed) yPos+=10;
        if(isDPressed) xPos+=10;
    }
    else
    {
        if(isWPressed) yPos-=30;
        if(isAPressed) xPos-=30;
        if(isSPressed) yPos+=30;
        if(isDPressed) xPos+=30;
    }


    // 边界检查
    if (xPos < 0) xPos = 0;
    if (xPos > width() - 32) xPos = width() - 32;
    if (yPos < 0) yPos = 0;
    if (yPos > height() - 32) yPos = height() - 32;

    // 根据移动方向设置动画
    if (isWPressed) {
        currentAnimationDirection = "up";
    } else if (isAPressed) {
        currentAnimationDirection = "left";
    } else if (isSPressed) {
        currentAnimationDirection = "down";
    } else if (isDPressed) {
        currentAnimationDirection = "right";
    } else {
        animationTimer->stop();  // 无移动时停止动画
    }

    // 移动角色位置（这里只是视觉上的，实际动画会在showAnimation中处理）
    characterLabel->move(xPos, yPos);

    // 重启动画定时器
    if (animationTimer->isActive() == false) {
        animationTimer->start(200);  // 动画播放速度，可以根据需要调整
        currentAnimationFrame = 0;  // 重置动画帧
    }
}

void MainWindow::showAnimation()
{
    // 直接访问正确的数组和帧
    QPixmap** currentImages;
    if (currentAnimationDirection == "up") {
        currentImages = upImages;
    } else if (currentAnimationDirection == "down") {
        currentImages = downImages;
    } else if (currentAnimationDirection == "left") {
        currentImages = leftImages;
    } else if (currentAnimationDirection == "right") {
        currentImages = rightImages;
    } else {
        // 处理未知方向或错误情况
        return;
    }

    QPixmap* currentFrame = currentImages[currentAnimationFrame % 4];
    characterLabel->setPixmap(*currentFrame);
    currentAnimationFrame++;
}


void MainWindow::keyPressEvent(QKeyEvent *event)
{
    //检测哪个键按下
    switch(event->key()){
    case Qt::Key_W:
        isWPressed = true;
        break;
    case Qt::Key_A:
        isAPressed = true;
        break;
    case Qt::Key_S:
        isSPressed = true;
        break;
    case Qt::Key_D:
        isDPressed = true;
        break;
    case Qt::Key_Shift:
        isShiftPressed = true;
        break;
    default:
        QMainWindow::keyPressEvent(event);
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event)
{
    //检测哪个键松开
    switch(event->key()){
    case Qt::Key_W:
        isWPressed = false;
        break;
    case Qt::Key_A:
        isAPressed = false;
        break;
    case Qt::Key_S:
        isSPressed = false;
        break;
    case Qt::Key_D:
        isDPressed = false;
        break;
    case Qt::Key_Shift:
        isShiftPressed = false;
        break;
    default:
        QMainWindow::keyReleaseEvent(event);
    }
}
