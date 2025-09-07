#include "bullet.h"
#include "config.h"

Bullet::Bullet()
{
    //加载子弹资源
    m_Bullet.load(BULLET_PATH);

    //子弹坐标
    m_X = GAME_WIDTH * 0.5 - m_Bullet.width() * 0.5;
    m_Y = GAME_HEIGHT;

    //子弹状态  均默认空闲
    m_Free = true;

    //子弹速度
    m_Speed1 = BULLET_SPEED;
    m_Speed2 = BULLET_RESPEED;

    //子弹边框
    m_Rect.setWidth(m_Bullet.width());
    m_Rect.setHeight(m_Bullet.height());
    m_Rect.moveTo(m_X,m_Y);
}

void Bullet::updatePosition()
{
    //空闲状态子弹
    if(m_Free)
    {
        return;
    }

    m_X += m_Speed1;
    m_Rect.moveTo(m_X,m_Y);

    //如果超出屏幕  则重置空闲状态
    if(m_X >= GAME_WIDTH+m_Rect.width())  //完全超过屏幕则消失
    {
        m_Free = true;
    }
}

void Bullet::receiveBullet()
{
    //空闲状态接收子弹
    if(m_Free)
    {
        return;
    }

    m_X -= m_Speed2;
    m_Rect.moveTo(m_X,m_Y);

    //如果超出屏幕  则重置空闲状态
    if(m_X <= - m_Rect.width())  //完全超过屏幕则消失
    {
        m_Free = true;
    }
}
