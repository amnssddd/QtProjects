#ifndef MAINSCENE_H
#define MAINSCENE_H

#include <QWidget>
#include <QDebug>
#include <QTimer>
#include <QPainter>
#include <QKeyEvent>
#include <ctime>
#include <QMessageBox>

#include "mainwindow.h"
#include "config.h"
#include "map.h"
#include "hero.h"
#include "enemy.h"
#include "heart.h"
#include "bullet.h"
#include "boss.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainScene;
}
QT_END_NAMESPACE

class MainScene : public QWidget
{
    Q_OBJECT

public:
    MainScene(QWidget *parent = nullptr);
    ~MainScene();

    //初始化场景
    void initScene();
    //启动游戏
    void playGame();
    //更新游戏中所有元素的坐标
    void updatePosition();
    //绘制事件
    void paintEvent(QPaintEvent *);
    //键盘事件
    void keyPressEvent(QKeyEvent *event);
    void keyReleaseEvent(QKeyEvent * event);
    //停止游戏
    void stopTheGame();
    //角色移动
    void movePosition();
    //敌人出场
    void enemyToScene();
    //爱心出场
    void heartToScene();
    //接收的子弹出场
    void bulletToScene();
    //碰撞检测
    void collisionDetection();

    //停止所有的计时器
    void stopAllTimer();

private:
    Ui::MainScene *ui;

    QTimer m_timer;
    bool isAPressed=false, isDPressed=false, isShiftPressed=false,isSpacePressed=false;

    //跳跃功能
    bool isJumping = false;  // 是否正在跳跃
    double jumpSpeed = 6;   // 跳跃的初始速度
    double gravity = 1;    // 重力加速度
    double jumpHeight = 200; // 跳跃的最大高度
    double jumpTime = 0;     // 跳跃的时间计数器

    // 当前血量
    int m_currentHealth;

    //攻击
    bool attack = false;  //攻击标志位
    //int attackCounter = 0;  // 攻击计数器
    //int attackCooldown = 0;  // 攻击冷却时间

    //可发射的子弹数
    int m_currentBullet = 6;  //场上共存在10颗子弹，其中6颗为发射子弹

    //地图对象
    Map m_map;

    //角色对象
    Hero m_hero;

    //敌人数组
    Enemy m_enemys[ENEMY_NUM];

    //爱心数组
    Heart m_hearts[HEART_NUM];

    //可接收的子弹数组
    Bullet m_reBullet[BULLET_NUM];

    //BOSS对象
    Boss m_boss;

    //游戏分数
    int m_score;

    //敌人出场间隔记录
    int m_recorder = 0;
    //爱心出场间隔记录
    int m_heartRecorder = 0;
    //子弹出场间隔记录
    int m_bulletRecorder = 0;

private slots:
    void onSkillActivated();  // 声明槽函数

};
#endif // MAINSCENE_H
