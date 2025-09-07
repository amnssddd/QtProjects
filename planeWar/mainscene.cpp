#include "mainscene.h"
#include "config.h"

#include <QIcon>
#include <QPainter>
#include <QMouseEvent>
#include <ctime>
#include <QSound>
#include <QMessageBox>

MainScene::MainScene(QWidget *parent)
    : QWidget(parent)
    , m_currentHealth(100)
    , m_score(0)
{
    //隐藏鼠标
    QWidget::setCursor(QCursor(Qt::BlankCursor));

    //调用初始化场景
    initScene();

    //启动游戏
    playGame();

}

MainScene::~MainScene() {}







void MainScene::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    //绘制地图
    painter.drawPixmap(0,m_map.m_map1_posY,m_map.m_map1);  //x y 对象
    painter.drawPixmap(0,m_map.m_map2_posY,m_map.m_map2);

    //绘制英雄飞机
    painter.drawPixmap(m_hero.m_X,m_hero.m_Y,m_hero.m_Plane);

    /*测试子弹
    painter.drawPixmap(temp_Bullet.m_X,temp_Bullet.m_Y,temp_Bullet.m_Bullet);
    */

    //绘制子弹
    for(int i = 0; i < BULLET_NUM; i++)
    {
        //如果非空闲则绘制子弹
        if(m_hero.m_bullets[i].m_Free == false)
        {
            painter.drawPixmap(m_hero.m_bullets[i].m_X,m_hero.m_bullets[i].m_Y,m_hero.m_bullets[i].m_Bullet);
        }
    }

    //绘制敌机
    for(int i = 0; i < ENEMY_NUM; i++)
    {
        if(m_enemys[i].m_Free == false)
        {
            painter.drawPixmap(m_enemys[i].m_X,m_enemys[i].m_Y,m_enemys[i].m_enemy);
        }
    }

    //绘制爆炸
    for(int i = 0; i < BOMB_NUM; i++)
    {
        if(m_bombs[i].m_Free == false)
        {
            painter.drawPixmap(m_bombs[i].m_X,m_bombs[i].m_Y,
                                m_bombs[i].m_pixArr[m_bombs[i].m_index]);
        }
    }

    // 绘制血条
    painter.setPen(Qt::black);  // 设置血条边框颜色
    painter.drawRect(10, 10, 200, 20);  // 绘制血条外框
    painter.setBrush(Qt::red);  // 设置血条颜色
    painter.drawRect(11, 11, m_currentHealth * 2, 18);  // 绘制血条，长度根据血量变化

    // 绘制分数
    painter.setPen(Qt::red);  // 设置分数颜色为红色
    QFont font("Arial", 18, QFont::Bold);  // 设置字体
    painter.setFont(font);
    QString scoreText = QString("Score: %1").arg(m_score);  // 显示分数
    painter.drawText(width() - 150, 30, scoreText);  // 在右上角绘制分数

}

void MainScene::mouseMoveEvent(QMouseEvent * event)
{
    setMouseTracking(true);   //不需要一直按着鼠标也能让飞机移动
    int x = event->x() - m_hero.m_Rect.width() * 0.5;
    int y = event->y() - m_hero.m_Rect.height() * 0.5;

    //边境检测
    if(x <= 0)
    {
        x = 0;
    }
    if(x >= GAME_WIDTH - m_hero.m_Rect.width())
    {
        x = GAME_WIDTH - m_hero.m_Rect.width();
    }
    if(y <= 0)
    {
        y = 0;
    }
    if(y >= GAME_HEIGHT - m_hero.m_Rect.height())
    {
        y = GAME_HEIGHT - m_hero.m_Rect.height();
    }
    m_hero.setPosition(x,y);
}

void MainScene::enemyToScene()
{
    m_recorder++;
    //未达到出场间隔 直接return
    if(m_recorder < ENEMY_INTERVAL)
    {
        return;
    }
    m_recorder = 0;   //重置敌机刷新时间间隔
    for(int i = 0; i < ENEMY_NUM; i++)
    {
        //如果是空闲敌机 出场
        if(m_enemys[i].m_Free)
        {
            m_enemys[i].m_Free = false;

            //坐标
            m_enemys[i].m_X = rand()%(GAME_WIDTH - m_enemys[i].m_Rect.width());
            m_enemys[i].m_Y = -m_enemys[i].m_Rect.height();
            break;        //确保一次只有一架敌机出现
        }
    }
}

void MainScene::collisionDetection()
{
    // 遍历所有的非空闲的敌机（出场敌机）
    for (int i = 0; i < ENEMY_NUM; i++)
    {
        // 如果是空闲飞机（未出场），则找下一架飞机
        if (m_enemys[i].m_Free)
        {
            continue;
        }
        // 如果敌机和英雄飞机相交，则发生碰撞
        if (m_hero.m_Rect.intersects(m_enemys[i].m_Rect))
        {
            // 减少血量
            m_currentHealth -= 20;
            if (m_currentHealth < 0) m_currentHealth = 0;  // 防止血量小于0

            if(m_currentHealth == 0)
            {
                m_Timer.stop();   // 停止计时器
                QMessageBox::information(this, "Game Over", "Your health is 0. Game Over!"); // 显示游戏结束提示
                return;  // 退出碰撞检测函数
            }
            // 将敌机置为空闲
            m_enemys[i].m_Free = true;

            // 播放爆炸效果
            for (int k = 0; k < BOMB_NUM; k++)
            {
                if (m_bombs[k].m_Free)
                {
                    // 爆炸音效
                    // QSound::play(SOUND_BOMB);

                    // 空闲的爆炸，可以播放爆炸
                    m_bombs[k].m_Free = false;
                    // 更新爆炸坐标
                    m_bombs[k].m_X = m_enemys[i].m_X;
                    m_bombs[k].m_Y = m_enemys[i].m_Y;
                    break;
                }
            }
        }
    }

    // 遍历所有非空闲的子弹
    for (int i = 0; i < ENEMY_NUM; i++)
    {
        if (m_enemys[i].m_Free)
        {
            continue;
        }

        for (int j = 0; j < BULLET_NUM; j++)
        {
            if (m_hero.m_bullets[j].m_Free)
            {
                continue;
            }

            if (m_enemys[i].m_Rect.intersects(m_hero.m_bullets[j].m_Rect))
            {
                m_enemys[i].m_Free = true;
                m_hero.m_bullets[j].m_Free = true;

                // 增加分数
                m_score += 10;

                for (int k = 0; k < BOMB_NUM; k++)
                {
                    if (m_bombs[k].m_Free)
                    {
                        // 爆炸音效
                        // QSound::play(SOUND_BOMB);

                        m_bombs[k].m_Free = false;
                        m_bombs[k].m_X = m_enemys[i].m_X;
                        m_bombs[k].m_Y = m_enemys[i].m_Y;
                        break;
                    }
                }
            }
        }
    }

}
