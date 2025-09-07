#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QKeyEvent>
#include <QMainWindow>
#include <QTimer>
#include <QLabel>
#include <QPixmap>
#include <QImage>
#include <QPropertyAnimation>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QLabel *characterLabel;
    QTimer *timer;
    QTimer *animationTimer;
    bool isWPressed, isAPressed, isSPressed, isDPressed, isShiftPressed;
    int xPos, yPos;
    QPixmap *upImages[4], *downImages[4], *leftImages[4], *rightImages[4];
    int currentAnimationFrame;
    QString currentAnimationDirection;

private:
    void updateGame();
    void showAnimation();

protected:
    //void paintEvent(QPaintEvent *event)override;
    void keyPressEvent(QKeyEvent *event)override;
    void keyReleaseEvent(QKeyEvent *event)override;

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
