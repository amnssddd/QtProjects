#ifndef BOSS_H
#define BOSS_H

#include "config.h"

#include <QTimer>
#include <QRect>
#include <QPainter>
#include <QPixmap>
#include <QVector>
#include <QObject>

class Boss : public QObject  // 继承自 QObject
{
    Q_OBJECT  // 宏，用于支持信号和槽

public:
    Boss();

    //绘制boss血条
    void drawBossHealthBar(QPainter& painter);

    /*******  技能  *******/
    void startSkillTimer();  //技能计时器

    //魔法阵
    void drawMagicCircles(QPainter& painter);  // 绘制魔法阵
    void startMagicCircles();  // 启动魔法阵
    QVector<QRect> getActiveMagicCircles() const;  // 获取激活的魔法阵矩形列表

    //激光
    void startLaserTimer();  //启动激光定时器（在该技能释放过程中每隔3000ms发射一道）
    void fireLaser();        //发射激光
    void stopLaserTimer();   //停止发射激光
    void resetLaserTimer();  //重置激光发射逻辑，用于技能切换时
    void updateLasers();     //更新激光位置
    void drawLasers(QPainter& painter);   //绘制激光

    //落冰
    void startIceTimer();  //启动冰块定时器
    void stopIceTimer();   //暂停冰块定时器
    void spawnIce();       //生成冰块
    void updateIces();     //更新冰块位置
    void drawIces(QPainter& painter);  //绘制落冰

    //恢复
    void startHealingTimer();   //启动治疗图片生成定时器
    void generateHealing();     //生成治疗图片
    void increaseHealth();      //恢复血量
    void stopHealing();         //停止治疗
    void drawHealing(QPainter& painter);  //绘制治疗图片

public:
    QRect m_Rect;
    QPixmap m_boss;   //boss图片
    int m_X,m_Y;      //boss位置
    int m_bossHealth = BOSS_HEALTH;  // Boss 的当前血量

    QTimer skillTimer;  // 技能释放定时器（需要在mainscene中暂停，所以要用public）
    bool bossSkillTimerStarted = false;  // 标记技能定时器是否启动

    /******  魔法阵  ******/
    QPixmap magicCirclePixmap;  // 魔法阵图片
    QVector<QTimer*> magicCircleTimers;  // 使用指针存储定时器
    QVector<QRect> magicCircleRects;   // 存储每个魔法阵的位置
    int magicCircleDuration = SKILL_MAGIC_DURATION;   // 魔法阵显示时间（毫秒）
    QVector<bool> magicCircleActive;   // 存储每个魔法阵的激活状态
    QVector<bool> magicCircleHit;  // 标记角色是否触碰过该魔法阵

    /******  激光  ******/
    QPixmap laserPixmap;  // 激光图片
    struct Laser {
        QRect rect;       // 激光的位置
        bool hasCollided = false; // 标记是否已经与角色碰撞过
    };
    QVector<Laser> lasers;  // 存储激光
    QTimer laserTimer;  // 激光发射定时器
    int laserCount = 0;  // 当前技能2中已发射的激光次数
    bool isLaserFiring = false;  // 是否正在发射激光
    //QVector<bool> hasCollided;   //标记角色是否触碰过该激光

    /******  落冰  ******/
    QPixmap icePixmap;
    struct Ice {
        QRect rect;       // 冰块的位置
        bool hasCollided = false; // 标记是否已经与角色碰撞过
    };
    QVector<Ice> ices;  // 存储冰块
    QTimer iceTimer;    // 冰块生成定时器

    /******  治愈  ******/
    QPixmap healingPixmap;
    struct Healing {
        QRect rect;       // 治疗图片的位置
        bool hasGenerated = false; // 标记是否已经生成治疗图片
    };
    QTimer healingTimer;     // 治疗图片生成定时器
    QTimer healthRegenTimer; // 血量恢复定时器
    QVector<Healing> healings;  // 存储治疗图片
    bool isHealingInterrupted = false; // 标记治疗是否被中断


    QVector<std::function<void()>> skills;  // 技能函数列表

private:
    //技能表
    void skill1();    //魔法阵
    void skill2();    //激光
    void skill3();    //落冰
    void skill4();    //治愈

signals:
    void skillActivated();  // 定义一个信号，用于通知技能触发

};

#endif // BOSS_H
