#include "enemy.h"
#include "config.h"

Enemy::Enemy() {
    m_enemy.load(ENEMY_PATH);
    m_bossEnemy.load(ENEMY_BOSSBULLET_PATH);

    //敌机位置
    m_X = GAME_WIDTH;
    m_Y = GAME_HEIGHT/2;

    //敌人子弹状态
    m_Free = true;

    //敌机速度
    m_Speed = ENEMY_SPEED;

    //敌机矩形框 （碰撞检测）
    m_Rect.setWidth(m_enemy.width());
    m_Rect.setHeight(m_enemy.height());
    m_Rect.moveTo(m_X,m_Y);
}

void Enemy::updatePosition()
{
    //空闲状态敌人
    if(m_Free)
    {
        return;
    }

    m_X -= m_Speed;
    m_Rect.moveTo(m_X,m_Y);

    //如果超出屏幕  则重置空闲状态
    if(m_X <= - m_Rect.width())  //敌机完全超过屏幕则消失
    {
        m_Free = true;
    }
}
