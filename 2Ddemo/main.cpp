/*#include "mainscene.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainScene w;
    w.show();
    return a.exec();
}
*/

#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    MainWindow mainWindow;
    mainWindow.setWindowTitle("游戏主界面");
    mainWindow.setWindowIcon(QIcon(":res/hero.png"));
    mainWindow.resize(1136, 640);
    mainWindow.setFixedSize(1136, 640);  // 设置窗口大小固定
    mainWindow.show();

    return a.exec();
}
