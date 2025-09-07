#include "customslider.h"

void customslider::mousePressEvent(QMouseEvent *ev)
{
    //主要应先调用父类的鼠标点击处理事件
    QSlider::mousePressEvent(ev);
    //获取鼠标位置，这里不能从ev取值（如果拖动则鼠标刚开始点击的位置没有意义）
    double pos = ev->pos().x() / (double)width();
    setValue(pos * (maximum() - minimum()) + minimum());
    //发送自定义的鼠标单击信号
    emit customSliderClicked();
}
