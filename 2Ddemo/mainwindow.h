#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QPushButton>
#include "mainscene.h"  // 包含游戏场景的头文件

class MainWindow : public QWidget {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void startGame();  // 开始游戏
    void exitGame();   // 退出游戏

private:
    QPushButton *startButton;  // 开始游戏按钮
    QPushButton *exitButton;   // 退出游戏按钮
};

#endif // MAINWINDOW_H
