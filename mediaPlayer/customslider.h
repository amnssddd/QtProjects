#ifndef CUSTOMSLIDER_H
#define CUSTOMSLIDER_H

//重载mouseMovedEvent事件
//使用事件过滤器eventFilter
#include <QSlider>
#include <QMouseEvent>
#include <QCoreApplication>

class customslider : public QSlider
{
    Q_OBJECT
public:
    customslider(QWidget *parent = 0) : QSlider(parent)
    {
    }

protected:
    void mousePressEvent(QMouseEvent *ev); //重写QSlider的mousePressEvent事件

signals:
    void customSliderClicked();  //自定义的鼠标单击信号，用于捕获并处理
};

#endif // CUSTOMSLIDER_H
