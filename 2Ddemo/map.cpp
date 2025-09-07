#include "map.h"
#include "config.h"

#include <QDebug>

Map::Map() {
    //加载图片资源
    m_map1.load(MAP_PATH);
    m_map2.load(MAP_PATH);

    //初始化x坐标
    m_map1_PosX = 0;
    m_map2_PosX = GAME_WIDTH;

    //地图滚动速度
    m_scorll_speed = MAP_SCROLL_SPEED;
}

//分别处理第一张图片和第二张图片的移动
void Map::mapPosition()
{
    //处理第一张图片
    m_map1_PosX -= m_scorll_speed;
    if(m_map1_PosX <= -GAME_WIDTH)
    {
        m_map1_PosX = 0;
    }

    //处理第二张图片
    m_map2_PosX -= m_scorll_speed;
    if(m_map2_PosX <= 0)
    {
        m_map2_PosX = GAME_WIDTH;
    }
}
