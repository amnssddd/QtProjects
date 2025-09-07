#ifndef HEART_H
#define HEART_H

#include <QPixmap>

class Heart
{
public:
    Heart();

    void updatePosition();

public:
    QPixmap m_heart;

    //位置
    int m_X;
    int m_Y;

    //爱心边框
    QRect m_rect;

    //状态
    bool m_Free;

    //速度
    int m_Speed;

};

#endif // HEART_H
