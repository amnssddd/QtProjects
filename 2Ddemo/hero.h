#ifndef HERO_H
#define HERO_H

#include <QRect>
#include <QColor>
#include <QPixmap>
#include <bullet.h>

class Hero
{
public:
    Hero();  // 构造函数

    void shoot();

public:
    QPixmap m_hero;
    QRect rect;  // 角色的矩形区域
    QColor color;  // 角色的颜色（矩形）

    int xPos, yPos;   //初始位置

    //弹匣
    Bullet m_bullets[BULLET_NUM];  //数组形式，弹夹最多只有6颗子弹

};

#endif // HERO_H
