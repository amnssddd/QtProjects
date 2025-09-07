#include "boss.h"

#include <QRandomGenerator>
#include <functional>
#include <QDebug>

Boss::Boss() {
    //BOSS相关信息
    m_boss.load(BOSS_PATH);
    m_X = GAME_WIDTH-BOSS_WIDTH;
    m_Y = GAME_HEIGHT-BOSS_HEIGHT-40;
    m_Rect.setWidth(m_boss.width());
    m_Rect.setHeight(m_boss.height());
    m_Rect.moveTo(m_X,m_Y);

    // 初始化技能列表
    skills.append([this]() { skill1(); });
    skills.append([this]() { skill2(); });
    skills.append([this]() { skill3(); });
    skills.append([this]() { skill4(); });

    // 初始化技能定时器
    skillTimer.setInterval(BOSS_INTERVAL);  // 10秒间隔
    bool connected = connect(&skillTimer, &QTimer::timeout, this, [this]() {
        qDebug() << "信号与槽连接成功";  // 确保回调被触发
        if (!skills.empty()) {
            int randomIndex = QRandomGenerator::global()->bounded(skills.size());
            skills[randomIndex]();  // 触发随机技能
        }
    });
    if (!connected) {
        qDebug() << "信号与槽连接失败";
    }

    //加载技能图片
    magicCirclePixmap.load(SKILL_MAGIC_PATH);  //加载魔法阵图片
    laserPixmap.load(SKILL_LASER_PATH);        //加载激光图片
    icePixmap.load(SKILL_ICE_PATH);            //加载落冰图片
    healingPixmap.load(SKILL_HEALING_PATH);    //加载治疗图片

    //初始化魔法阵
    for (int i = 0; i < SKILL_MAGIC_NUM; ++i) {
        magicCircleRects.append(QRect());
        magicCircleActive.append(false);
        magicCircleHit.append(false);  // 初始化触碰标志为 false

        QTimer* timer = new QTimer(this);  // 创建定时器指针
        connect(timer, &QTimer::timeout, this, [this, i]() {
            magicCircleActive[i] = false;  // 禁用魔法阵
        });
        magicCircleTimers.append(timer);  // 存储定时器指针
    }
}

//绘制血条
void Boss::drawBossHealthBar(QPainter& painter)
{
    // 血条的宽度和高度
    const int healthBarWidth = 500;
    const int healthBarHeight = 20;

    // 计算血条的 X 和 Y 坐标，使其位于窗口底部正中间
    int healthBarX = (GAME_WIDTH - healthBarWidth) / 2;  // 水平居中
    int healthBarY = GAME_HEIGHT - healthBarHeight - 10;  // 距离底部 10 像素

    // 绘制血条外框
    painter.setPen(Qt::black);  // 设置血条边框颜色
    painter.drawRect(healthBarX, healthBarY, healthBarWidth, healthBarHeight);

    // 绘制血条
    painter.setBrush(Qt::red);  // 设置血条颜色
    int currentHealthWidth = static_cast<int>(m_bossHealth / 2);  // 根据血量计算血条长度
    painter.drawRect(healthBarX + 1, healthBarY + 1, currentHealthWidth, healthBarHeight - 2);

    // 恢复默认填充颜色（透明）
    painter.setBrush(Qt::NoBrush);
}

void Boss::startSkillTimer()
{
    skillTimer.start();  // 启动技能定时器
}
/********************************************************************************************/
//绘画魔法阵(QPainter)
void Boss::drawMagicCircles(QPainter &painter)
{
    for (int i = 0; i < SKILL_MAGIC_NUM; ++i) {
        if (magicCircleActive[i] && !magicCirclePixmap.isNull()) {
            painter.drawPixmap(magicCircleRects[i].topLeft(), magicCirclePixmap);
        }
    }
}

//生成魔法阵（技能1）
void Boss::startMagicCircles()
{
    for (int i = 0; i < SKILL_MAGIC_NUM; ++i) {
        if (!magicCircleActive[i]) {
            int x = QRandomGenerator::global()->bounded(GAME_WIDTH - magicCirclePixmap.width() - BOSS_WIDTH);
            int y = QRandomGenerator::global()->bounded(100,GAME_HEIGHT - magicCirclePixmap.height() - HERO_HEIGHT);
            magicCircleRects[i] = QRect(x, y, magicCirclePixmap.width(), magicCirclePixmap.height());
            magicCircleActive[i] = true;
            magicCircleTimers[i]->start(magicCircleDuration);  // 启动定时器（魔法阵持续时间）
        }
    }
}

//遍历所有魔法阵，实现触碰掉血
QVector<QRect> Boss::getActiveMagicCircles() const
{
    QVector<QRect> activeCircles;
    for (int i = 0; i < magicCircleRects.size(); ++i) {
        if (magicCircleActive[i]) {
            activeCircles.append(magicCircleRects[i]);
        }
    }
    return activeCircles;
}
/********************************************************************************************/
//启动激光定时器
void Boss::startLaserTimer()
{
    if (!isLaserFiring) {  // 确保不会重复启动激光发射逻辑
        laserCount = 0;  // 重置激光发射次数
        isLaserFiring = true;  // 设置标志为正在发射激光

        // 立即发射第一道激光
        fireLaser();

        // 设置定时器，3秒后发射第二道激光
        laserTimer.setSingleShot(true);  // 设置为单次触发
        laserTimer.setInterval(SKILL_LASER_INTERVAL);  // 设置间隔为3秒
        connect(&laserTimer, &QTimer::timeout, this, &Boss::fireLaser);  // 连接定时器超时信号到发射激光槽函数
        laserTimer.start();  // 启动定时器
    }
}

//发射激光
void Boss::fireLaser()
{
    if (laserCount < 2) {  // 确保只发射两次激光
        // 创建激光的初始位置（屏幕右侧）
        int laserX = GAME_WIDTH;  // 激光从屏幕右侧开始
        int laserY = QRandomGenerator::global()->bounded(GAME_FLOORLEVEL-BOSS_HEIGHT/2,
                                                         GAME_FLOORLEVEL-laserPixmap.height());  // 随机高度
        // 添加激光到列表
        lasers.append({QRect(laserX, laserY, laserPixmap.width(), laserPixmap.height()), false});
        laserCount++;  // 增加已发射的激光次数

        qDebug() << "发射激光，当前数量：" << laserCount;
    }

    if (laserCount == 2) {  // 如果已经发射两次激光，停止定时器
        laserTimer.stop();
        isLaserFiring = false;  // 重置标志
    }
}

//停止激光发射
void Boss::stopLaserTimer()
{
    laserTimer.stop();  // 停止激光发射定时器
    lasers.clear();     // 清空所有激光
    laserCount = 0;     // 重置激光发射次数
    isLaserFiring = false;  // 重置标志
}

//重置激光发射
void Boss::resetLaserTimer()
{
    stopLaserTimer();  // 停止当前激光发射逻辑
    startLaserTimer();  // 重新启动激光发射逻辑
}

//更新激光位置（激光从左到右移动）
void Boss::updateLasers()
{
    for (int i = 0; i < lasers.size(); ) {
        Laser& laser = lasers[i];
        laser.rect.moveLeft(laser.rect.left() - SKILL_LASER_SPEED);  // 向左移动激光

        // 如果激光移出屏幕则移除
        if (laser.rect.right() < 0) {
            lasers.removeAt(i);
        } else {
            i++;
        }
    }
}

//绘制激光
void Boss::drawLasers(QPainter &painter)
{
    for (const Laser& laser : lasers) {
        painter.drawPixmap(laser.rect.topLeft(), laserPixmap);
    }
}
/********************************************************************************************/
//启动冰块定时器
void Boss::startIceTimer()
{
    // 停止并重置冰块定时器
    iceTimer.stop();
    iceTimer.setInterval(SKILL_ICE_INTERVAL);  // 每2秒生成一次冰块

    // 清空所有冰块
    ices.clear();

    // 断开旧的连接（如果存在）
    disconnect(&iceTimer, &QTimer::timeout, this, &Boss::spawnIce);

    // 重新连接信号到槽函数
    connect(&iceTimer, &QTimer::timeout, this, &Boss::spawnIce);

    // 启动定时器
    iceTimer.start();
}

//停止冰块定时器
void Boss::stopIceTimer()
{
    iceTimer.stop();  // 停止冰块生成定时器
    ices.clear();  // 清空所有冰块
}

//生成冰块
void Boss::spawnIce()
{
    int iceX = QRandomGenerator::global()->bounded(GAME_WIDTH - BOSS_WIDTH - icePixmap.width());
    int iceY = 0;  // 冰块从屏幕顶层出现
    ices.append({QRect(iceX, iceY, icePixmap.width(), icePixmap.height()), false});
}

//更新位置
void Boss::updateIces()
{
    for (int i = 0; i < ices.size(); ) {
        Ice& ice = ices[i];
        ice.rect.moveTop(ice.rect.top() + SKILL_ICE_SPEED);  // 向下移动冰块

        // 如果冰块移出屏幕则移除
        if (ice.rect.bottom() > GAME_HEIGHT) {
            ices.removeAt(i);
        } else {
            i++;
        }
    }

}

//绘制冰块
void Boss::drawIces(QPainter &painter)
{
    for (const Ice& ice : ices) {
        painter.drawPixmap(ice.rect.topLeft(), icePixmap);
    }
}
/********************************************************************************************/
//启动治疗图片生成定时器
void Boss::startHealingTimer()
{
    isHealingInterrupted = false;

    healingTimer.setInterval(SKILL_HEALING_INTERVAL);  // 每秒生成一次治疗
    connect(&healingTimer, &QTimer::timeout, this, &Boss::generateHealing);
    healingTimer.start();

    // 启动血量恢复定时器
    healthRegenTimer.setInterval(SKILL_HEALING_INTERVAL);  // 每秒恢复一次血量
    connect(&healthRegenTimer, &QTimer::timeout, this, &Boss::increaseHealth);
    healthRegenTimer.start();
}

//生成治疗图片
void Boss::generateHealing()
{
    //在boss处生成治疗特效
    int healingX = m_X;
    int healingY = m_Y;
    healings.append({QRect(healingX, healingY, healingPixmap.width(), healingPixmap.height()), false});
}

//恢复血量
void Boss::increaseHealth()
{
    if (!isHealingInterrupted) {  // 如果治疗没有被中断
        m_bossHealth += SKILL_HEALING_POWER;  // 增加 BOSS 的血量
        if (m_bossHealth > BOSS_HEALTH) {
            m_bossHealth = BOSS_HEALTH;  // 限制 BOSS 的最大血量
        }
        qDebug() << "BOSS血量增加，当前血量：" << m_bossHealth;
    }
}

//停止治疗
void Boss::stopHealing()
{
    healingTimer.stop();  // 停止治疗生成定时器
    healthRegenTimer.stop();  // 停止血量恢复定时器
    healings.clear();  // 清空所有治疗图片
    isHealingInterrupted = true;  // 标记治疗被中断
}

void Boss::drawHealing(QPainter &painter)
{
    for (const Healing& healing : healings) {
        painter.drawPixmap(healing.rect.topLeft(), healingPixmap);
    }
}

/********************************************************************************************/
void Boss::skill1()
{
    qDebug()<<"触发技能1";
    startMagicCircles();
    stopLaserTimer();       // 停止技能2激光发射
    stopIceTimer();         // 停止技能3的冰块生成
    stopHealing();          // 停止技能4的治疗功能
    emit skillActivated();  // 发出技能触发信号
}

void Boss::skill2()
{
    qDebug()<<"触发技能2";
    resetLaserTimer();      // 重置并启动激光发射
    stopIceTimer();         // 停止技能3的冰块生成
    stopHealing();          // 停止技能4的治疗功能
    emit skillActivated();  // 发出技能触发信号
}

void Boss::skill3()
{
    qDebug()<<"触发技能3";
    stopLaserTimer();       // 停止技能2激光发射
    startIceTimer();        // 启动冰块生成定时器
    stopHealing();          // 停止技能4的治疗功能
    emit skillActivated();  // 发出技能触发信号
}

void Boss::skill4()
{
    qDebug()<<"触发技能4";
    stopLaserTimer();       // 停止激光发射逻辑
    stopIceTimer();         // 停止技能3的冰块生成
    startHealingTimer();    // 启动治疗功能
    emit skillActivated();  // 发出技能触发信号
}
