#ifndef MAP_H
#define MAP_H

#include <QPixmap>

class Map
{
public:
    Map();

    //地图更新
    void mapPosition();

public:
    //地图图片
    QPixmap m_map1;
    QPixmap m_map2;

    //图片的x坐标
    int m_map1_PosX;
    int m_map2_PosX;

    //地图滚动速度
    int m_scorll_speed;

};

#endif // MAP_H
