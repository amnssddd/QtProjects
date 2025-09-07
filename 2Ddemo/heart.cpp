#include "heart.h"
#include "config.h"

Heart::Heart() {
    m_heart.load(HEART_PATH);  //加载图片

    //爱心位置
    m_X = GAME_WIDTH;
    m_Y = GAME_HEIGHT/2;

    //爱心状态
    m_Free = true;

    //爱心速度
    m_Speed = HEART_SPEED;

    //敌机矩形框 （碰撞检测）
    m_rect.setWidth(m_heart.width());
    m_rect.setHeight(m_heart.height());
    m_rect.moveTo(m_X,m_Y);
}

void Heart::updatePosition()
{
    //空闲状态爱心
    if(m_Free)
    {
        return;
    }

    m_X -= m_Speed;
    m_rect.moveTo(m_X,m_Y);

    //如果超出屏幕  则重置空闲状态
    if(m_X <= - m_rect.width())  //敌机完全超过屏幕则消失
    {
        m_Free = true;
    }
}

