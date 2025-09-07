#include "mainwindow.h"
#include <QApplication>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    // 设置整个窗口的背景图片
    QPalette palette = this->palette();
    palette.setBrush(QPalette::Window, QBrush(QPixmap(":res/background.png")));
    setPalette(palette);

    // 创建按钮
    startButton = new QPushButton("开始游戏", this);
    exitButton = new QPushButton("退出", this);
    startButton->setFixedSize(247, 60);
    exitButton->setFixedSize(247, 60);

    // 设置按钮的样式表
    startButton->setStyleSheet("QPushButton { "
                               "background-color: skyblue; "
                               "border-radius: 15px; "
                               "color: white; "
                               "font-size: 16px; "
                               "font-weight: bold; "
                               "border: 2px solid darkblue; "
                               "}"
                               "QPushButton:hover { "
                               "background-color: lightblue; "
                               "}"
                               "QPushButton:pressed { "
                               "background-color: darkblue; "
                               "}");
    exitButton->setStyleSheet(startButton->styleSheet());  // 两个按钮使用相同的样式

    // 创建布局
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(startButton);
    layout->addWidget(exitButton);

    // 设置窗口布局
    setLayout(layout);

    // 按钮居中
    layout->setAlignment(Qt::AlignCenter);

    // 设置布局的间距为 150px
    layout->setSpacing(100);

    //设置按钮背景
    //setStyleSheet("background-image: url(:res/buttonBG.png);");

    // 连接信号和槽
    connect(startButton, &QPushButton::clicked, this, &MainWindow::startGame);
    connect(exitButton, &QPushButton::clicked, this, &MainWindow::exitGame);
}

MainWindow::~MainWindow()
{
}

void MainWindow::startGame()
{
    MainScene *gameScene = new MainScene(nullptr);  // 确保没有父窗口
    gameScene->setAttribute(Qt::WA_DeleteOnClose);  // 确保窗口关闭时自动删除
    gameScene->show();  // 显示游戏窗口
    gameScene->raise();  // 将游戏窗口置顶
    gameScene->activateWindow();  // 激活游戏窗口
    this->hide();  // 隐藏主界面
}

void MainWindow::exitGame()
{
    // 退出程序
    QApplication::quit();
}
