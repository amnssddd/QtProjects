#include "hero.h"
#include "bullet.h"
#include "config.h"

Hero::Hero()
{
    m_hero.load(HERO_PATH);

    xPos = 20;
    yPos = GAME_FLOORLEVEL;

    /* 初始化角色的矩形区域和颜色(测试)
    rect = QRect(xPos, yPos, HERO_WIDTH, HERO_HEIGHT);
    color = QColor(Qt::gray);  // 默认颜色为灰色
    */

    rect.setWidth(m_hero.width());
    rect.setHeight(m_hero.height());
}

void Hero::shoot()
{
    for(int i=0; i<BULLET_NUM;i++)
    {
        if(m_bullets[i].m_Free)  //子弹空闲则发射
        {
            m_bullets[i].m_Free = false;

            //子弹发射坐标
            m_bullets[i].m_X = xPos+10;
            m_bullets[i].m_Y = yPos+15;
            break;      //一次发射一颗子弹
        }
    }
}

