#include "mainscene.h"
#include "ui_mainscene.h"


MainScene::MainScene(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainScene)
    , m_currentHealth(HERO_HEALTH)
    , m_score(0)
{
    ui->setupUi(this);

    //游戏初始化
    initScene();

    //启动游戏
    playGame();

    // 连接 Boss 的技能触发信号到槽函数
    connect(&m_boss, &Boss::skillActivated, this, &MainScene::onSkillActivated);

    // 确保窗口可见
    setWindowFlags(windowFlags() | Qt::Window);  // 确保窗口独立
}

MainScene::~MainScene()
{
    delete ui;
}

void MainScene::initScene()  //只在游戏启动时调用一次，所以在该函数中无法启动定时器
{
    setFixedSize(GAME_WIDTH,GAME_HEIGHT);
    setWindowTitle(GAME_TITLE);
    setWindowIcon(QIcon(":res/hero.png"));

    //设置定时器（每隔10ms刷新一次）
    m_timer.setInterval(GAME_RATE);

    //敌人出场时间间隔 初始化
    m_recorder = 0;

    //随机数种子
    srand( (unsigned int)time(NULL) );

    //m_boss.startSkillTimer();

}

void MainScene::playGame()
{
    //启动定时器
    m_timer.start();

    //连接信号与槽，用于监听信号
    connect(&m_timer,&QTimer::timeout,[=](){
        //增加分数
        m_score++;
        //子弹出场
        bulletToScene();
        //敌人出场
        enemyToScene();
        //爱心出场
        heartToScene();
        //更新游戏中元素的坐标
        updatePosition();
        //绘制到屏幕中
        update();
        //碰撞检测
        collisionDetection();

        if(m_score >= BOSS_SCORE && !m_boss.bossSkillTimerStarted)  //只能启动一次，不能多次启动
        {
            m_boss.startSkillTimer();
            m_boss.bossSkillTimerStarted = true;
            qDebug() << "boss技能计时器已成功启动";
        }
    });
}

void MainScene::updatePosition()
{
    //更新地图的坐标
    m_map.mapPosition();

    //更新角色坐标
    movePosition();

    //按J攻击
    if(attack == true && m_currentBullet>0)
    {
/*
        for (int i = 0; i < attackCounter; i++) {  // 根据攻击计数发射子弹
            m_hero.shoot();
            m_currentBullet--;   //减少子弹
            if(m_currentBullet <=0)
            {
                m_currentBullet = 0;
                break;    //子弹用完停止发射
            }
        }
        attackCounter = 0;  // 重置攻击计数
*/
        m_hero.shoot();
        m_currentBullet--;
        if(m_currentBullet <=0)
        {
            m_currentBullet = 0;//子弹用完停止发射
        }
        attack = false;
    }

    //更新敌人坐标
    for(int i=0; i<ENEMY_NUM; i++)
    {
        if(m_enemys[i].m_Free == false)
        {
            m_enemys[i].updatePosition();
        }
    }

    //更新爱心坐标
    for(int i=0; i<HEART_NUM; i++)
    {
        if(m_hearts[i].m_Free == false)
        {
            m_hearts[i].updatePosition();
        }
    }

    //更新发射子弹坐标(shoot)
    for(int i=0; i<BULLET_NUM; i++)
    {
        if(m_hero.m_bullets[i].m_Free == false)
        {
            m_hero.m_bullets[i].updatePosition();
        }
    }

    //更新接收子弹坐标(receive)
    for(int i=0; i<BULLET_NUM; i++)
    {
        if(m_reBullet[i].m_Free == false)
        {
            m_reBullet[i].receiveBullet();
        }
    }

    //更新boss的激光位置
    m_boss.updateLasers();

    //更新boss的落冰位置
    m_boss.updateIces();
}

void MainScene::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    //绘制地图
    painter.drawPixmap(m_map.m_map1_PosX,0,m_map.m_map1);  //x y 对象
    painter.drawPixmap(m_map.m_map2_PosX,0,m_map.m_map2);

    /*绘制矩形（测试）
    painter.setBrush(m_hero.color);
    painter.setPen(Qt::black);  // 设置边框颜色
    painter.drawRect(m_hero.rect);  // 绘制矩形
    */

    painter.drawPixmap(m_hero.xPos,m_hero.yPos,m_hero.m_hero);

    // 恢复默认填充颜色（透明）
    painter.setBrush(Qt::NoBrush);

    //绘制敌人
    for(int i=0; i<ENEMY_NUM; i++)
    {
        if(m_enemys[i].m_Free == false)
        {
            if(m_score<BOSS_SCORE)
            {
                painter.drawPixmap(m_enemys[i].m_X,m_enemys[i].m_Y,m_enemys[i].m_enemy);
            }
            else
            {
                painter.drawPixmap(m_enemys[i].m_X,m_enemys[i].m_Y,m_enemys[i].m_bossEnemy);
            }
        }
    }

    //绘制爱心
    for(int i=0; i<HEART_NUM; i++)
    {
        if(m_hearts[i].m_Free == false)
        {
            painter.drawPixmap(m_hearts[i].m_X,m_hearts[i].m_Y,m_hearts[i].m_heart);
        }
    }

    //绘制发射子弹
    for(int i=0; i<BULLET_NUM; i++)
    {
        if(m_hero.m_bullets[i].m_Free == false)
        {
            painter.drawPixmap(m_hero.m_bullets[i].m_X,m_hero.m_bullets[i].m_Y,m_hero.m_bullets[i].m_Bullet);
        }
    }

    //绘制接收子弹
    for(int i=0; i<BULLET_NUM; i++)
    {
        if(m_reBullet[i].m_Free == false)
        {
            painter.drawPixmap(m_reBullet[i].m_X,m_reBullet[i].m_Y,m_reBullet[i].m_Bullet);
        }
    }

    //绘制自己血条边框和血条
    painter.setPen(Qt::black);  // 设置血条边框颜色
    painter.drawRect(10, 10, HERO_HEALTH*2, 20);  // 绘制血条外框
    painter.setBrush(Qt::red);  // 设置血条颜色
    painter.drawRect(11, 11, m_currentHealth * 2, 18);  // 绘制血条，长度根据血量变化
    // 恢复默认填充颜色（透明）
    painter.setBrush(Qt::NoBrush);

    // 绘制分数
    painter.setPen(Qt::red);  // 设置分数颜色为红色
    QFont font("Arial", 18, QFont::Bold);  // 设置字体
    painter.setFont(font);
    QString scoreText = QString("Score: %1").arg(m_score);  // 显示分数
    painter.drawText(GAME_WIDTH-200, 30, scoreText);  // 在右上角绘制分数

    // 绘制子弹数量
    painter.setPen(Qt::green);  // 设置分数颜色为绿色
    QFont bulletFont("Arial", 24);
    painter.setFont(bulletFont);
    QString bulletText = QString("Bullets: %1").arg(m_currentBullet);  // 显示子弹数
    painter.drawText(10, 80, bulletText);  // 在右上角绘制子弹

    //boss出场
    if(m_score >= BOSS_SCORE)
    {

        /*方块测试
        painter.setBrush(Qt::blue);
        painter.setPen(Qt::blue);
        painter.drawRect(GAME_WIDTH-BOSS_WIDTH,GAME_HEIGHT-BOSS_HEIGHT-40,BOSS_WIDTH,BOSS_HEIGHT);
        painter.setBrush(Qt::NoBrush);*/

        painter.drawPixmap(m_boss.m_X,m_boss.m_Y,BOSS_WIDTH,BOSS_HEIGHT,m_boss.m_boss);

        //绘制boss血条（封装在函数中）
        m_boss.drawBossHealthBar(painter);

        //绘制魔法阵
        m_boss.drawMagicCircles(painter);

        //绘制激光
        m_boss.drawLasers(painter);

        //绘制落冰
        m_boss.drawIces(painter);

        //绘制治疗效果
        m_boss.drawHealing(painter);
    }

}

void MainScene::keyPressEvent(QKeyEvent *event)
{
    //检测哪个键按下
    switch(event->key()){
    case Qt::Key_W:
        if (!isJumping) {  // 只有在没有跳跃时才开始跳跃
            isJumping = true;
            jumpTime = 0;  // 重置跳跃时间
        }
        break;
    case Qt::Key_A:
        isAPressed = true;
        break;
    case Qt::Key_D:
        isDPressed = true;
        break;
    case Qt::Key_Space:
        stopTheGame();
        break;
    case Qt::Key_Shift:
        isShiftPressed = true;
        break;
    case Qt::Key_J:  //按J键射击
        if(m_currentBullet>0)
        {
            attack = true;
            //attackCounter++;
            //attackCooldown = BULLET_INTERVAL;
        }
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

void MainScene::keyReleaseEvent(QKeyEvent *event)
{
    //检测哪个键松开
    switch(event->key()){
    case Qt::Key_A:
        isAPressed = false;
        break;
    case Qt::Key_D:
        isDPressed = false;
        break;
    case Qt::Key_Shift:
        isShiftPressed = false;
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

//暂停游戏
void MainScene::stopTheGame()
{
    if(!isSpacePressed)
    {
        m_timer.stop();
        m_boss.skillTimer.stop();
        isSpacePressed = true;
    }
    else
    {
        m_timer.start();
        m_boss.skillTimer.start();
        isSpacePressed = false;
    }
}

//角色移动
void MainScene::movePosition()
{
    //根据按键状态更新位置
    if(!isShiftPressed)
    {
        if(isAPressed) m_hero.xPos-=HERO_SPEED;
        if(isDPressed) m_hero.xPos+=HERO_SPEED;
    }
    else  //按住shift加速
    {
        if(isAPressed) m_hero.xPos-=HERO_FASTERSPEED;
        if(isDPressed) m_hero.xPos+=HERO_FASTERSPEED;
    }

    if (isJumping)
    {
        // 计算跳跃的垂直速度
        double verticalSpeed = jumpSpeed - gravity * jumpTime;
        m_hero.yPos -= verticalSpeed;  // 更新角色的垂直位置

        // 检查是否达到最大跳跃高度
        if (m_hero.yPos <= jumpHeight)  // 天花板高度为 GAME_HEIGHT-300
        {
            m_hero.yPos = jumpHeight;  // 限制角色不超过天花板
            verticalSpeed = -verticalSpeed;  // 反向速度，开始下落
        }

        // 检查是否落地（地面高度为 GAME_HEIGHT - 100）
        if (m_hero.yPos >= GAME_FLOORLEVEL)  // 地面高度
        {
            isJumping = false;  // 结束跳跃
            m_hero.yPos = GAME_FLOORLEVEL;  // 重置角色位置到地面
            jumpTime = 0;  // 重置跳跃时间
        }
        else
        {
            jumpTime += 0.1;  // 更新跳跃时间
        }
    }

    // 边界检查
    if (m_hero.xPos < 0) m_hero.xPos = 0;
    if (m_hero.xPos > GAME_WIDTH - HERO_WIDTH) m_hero.xPos = GAME_WIDTH - HERO_WIDTH;    //图片宽40

    m_hero.rect.moveTo(m_hero.xPos,m_hero.yPos);
}

void MainScene::enemyToScene()
{
    m_recorder++;
    //若未达到出场间隔，则返回
    if(m_recorder < ENEMY_INTERVAL)
    {
        return;
    }

    m_recorder = 0;   //重置！重置！重置！不然会全部一起出来

    for(int i=0 ;i < ENEMY_NUM ;i++)
    {
        if(m_enemys[i].m_Free)  //空闲子弹则出场
        {
            m_enemys[i].m_Free = false;
            m_enemys[i].m_X = GAME_WIDTH - m_enemys[i].m_Rect.width();
            m_enemys[i].m_Y = GAME_HEIGHT/2 + rand() % (GAME_FLOORLEVEL - GAME_HEIGHT/2 +1);
            break;
        }
    }
}

void MainScene::heartToScene()
{
    m_heartRecorder++;
    if(m_heartRecorder < HEART_INTERVAL)
    {
        return;
    }

    m_heartRecorder = 0; //重置

    for(int i=0 ;i < HEART_NUM ;i++)
    {
        if(m_hearts[i].m_Free)
        {
            m_hearts[i].m_Free = false;
            m_hearts[i].m_X = GAME_WIDTH - m_hearts[i].m_rect.width();
            m_hearts[i].m_Y = GAME_HEIGHT/2 + rand() % (GAME_FLOORLEVEL - GAME_HEIGHT/2 +1);
            break;
        }
    }
}

//需接收从右往左的子弹
void MainScene::bulletToScene()
{
    m_bulletRecorder++;
    if(m_bulletRecorder < BULLET_REINTERVAL)
    {
        return;
    }
    m_bulletRecorder = 0; //重置

    for(int i=0; i<BULLET_NUM;i++)
    {
        if(m_reBullet[i].m_Free)
        {
            m_reBullet[i].m_Free = false;
            m_reBullet[i].m_X = GAME_WIDTH - m_reBullet[i].m_Rect.width();
            m_reBullet[i].m_Y = GAME_HEIGHT/2 + rand() % (GAME_FLOORLEVEL - GAME_HEIGHT/2 +1);
            break;
        }
    }
}

//各种碰撞情况
void MainScene::collisionDetection()
{
    //遍历所有非空闲的敌人
    for(int i=0;i<ENEMY_NUM;i++)
    {
        if(m_enemys[i].m_Free)
        {
            continue;
        }

        //如果小方块与敌人相撞
        if(m_hero.rect.intersects(m_enemys[i].m_Rect))
        {
            //减少血量
            m_currentHealth -= 20;
            if(m_currentHealth < 0)
            {
                m_currentHealth = 0; //避免血量小于0
            }
            if(m_currentHealth == 0)
            {
                stopAllTimer();
                // 使用 QString::arg 动态插入分数
                QString message = QString("Your Score is %1. Game Over!").arg(m_score);  // 假设分数存储在 m_score 中
                QMessageBox::information(this, "Game Over", message);  // 显示游戏结束提示
                return;  // 退出碰撞检测函数
            }
            m_enemys[i].m_Free = true; //状态设置为空闲态，确保碰撞后消失
        }

        //如果发射子弹与敌人相撞
        //m_Free为发射时是否为空闲态；m_ReFree为接收时是否为空闲态
        //遍历所有非空闲的子弹
        for(int j = 0;j < BULLET_NUM ; j++)
        {
            //如果是空闲子弹，则执行下一次循环
            if(m_hero.m_bullets[j].m_Free)
            {
                continue;
            }
            if(m_enemys[i].m_Rect.intersects(m_hero.m_bullets[j].m_Rect))
            {
                m_enemys[i].m_Free = true;
                m_hero.m_bullets[j].m_Free = true;
            }
        }
    }

    //遍历所有非空闲的爱心
    for(int i=0; i<HEART_NUM; i++)
    {
        if(m_hearts[i].m_Free)
        {
            continue;
        }
        //如果与爱心相撞
        if(m_hero.rect.intersects(m_hearts[i].m_rect))
        {
            //增加血量
            m_currentHealth += 40;
            if(m_currentHealth > HERO_HEALTH)
            {
                m_currentHealth = HERO_HEALTH;
            }
            m_hearts[i].m_Free = true;
        }
        //爱心和子弹相撞无事发生，问就是要操作的
    }

    //接收子弹
    for(int i=0 ; i<BULLET_NUM; i++)
    {
        if(m_reBullet[i].m_Free)
        {
            continue;   //空闲状态跳过
        }
        //如果接受子弹
        if(m_hero.rect.intersects(m_reBullet[i].m_Rect))
        {
            m_currentBullet++;  //增加子弹
            if(m_currentBullet > 6)
            {
                m_currentBullet = 6;//最多6颗子弹
            }
            m_reBullet[i].m_Free = true;
        }
    }

    //打boss，遍历所有发射的子弹
    for(int i=0; i<BULLET_NUM; i++)
    {
        if(m_hero.m_bullets[i].m_Free)
        {
            continue;
        }
        //如果发射的子弹与boss相撞（需要boss出来后才会有该效果）
        if(m_hero.m_bullets[i].m_Rect.intersects(m_boss.m_Rect) && m_score > BOSS_SCORE)
        {
            //停止BOSS的治疗功能
            m_boss.stopHealing();

            m_boss.m_bossHealth -= HERO_DAMAGE;
            m_hero.m_bullets[i].m_Free = true;
            if(m_boss.m_bossHealth < 0)
            {
                m_boss.m_bossHealth = 0;
            }
            if(m_boss.m_bossHealth == 0)
            {
                //停止计时器
                stopAllTimer();
                QString message = QString("Your Score is %1. Graduation!").arg(m_score);
                QMessageBox::information(this, "You Win", message);
                return;  // 退出碰撞检测函数
            }
        }
    }
    //如果角色与boss相撞留20滴
    if(m_hero.rect.intersects(m_boss.m_Rect) && m_score > BOSS_SCORE)
    {
        //减少血量
        m_currentHealth = 20;
        if(m_currentHealth < 20)
        {
            m_currentHealth = 20; //血量固定为20
        }
    }

    // 遍历所有激活的魔法阵
    QVector<QRect> activeCircles = m_boss.getActiveMagicCircles();
    for (int i = 0; i < activeCircles.size(); ++i)
    {
        // 检查魔法阵是否激活且未被触碰
        if (m_boss.magicCircleActive[i] && !m_boss.magicCircleHit[i])
        {
            // 检测角色是否与魔法阵相交
            if (m_hero.rect.intersects(activeCircles[i]))
            {
                m_currentHealth -= BOSS_DAMAGE;  // 减少角色血量
                m_currentBullet = 0;  //特殊效果，子弹强制清0
                if (m_currentHealth < 0)
                {
                    m_currentHealth = 0; // 避免血量小于0
                }
                if (m_currentHealth == 0)
                {
                    //停止计时器
                    stopAllTimer();
                    QString message = QString("Your Score is %1. Game Over!").arg(m_score);
                    QMessageBox::information(this, "Game Over", message);
                    return;  // 退出碰撞检测函数
                }
                // 标记该魔法阵已被触碰
                m_boss.magicCircleHit[i] = true;
            }
        }
    }

    //遍历所有激光
    for (Boss::Laser& laser : m_boss.lasers) {
        // 如果激光已经与角色碰撞过，跳过
        if (laser.hasCollided) {
            continue;
        }

        // 检测激光是否与角色相交
        if (m_hero.rect.intersects(laser.rect)) {
            // 角色掉血
            m_currentHealth -= BOSS_DAMAGE;  // 每次碰撞减少40血量
            if (m_currentHealth < 0) {
                m_currentHealth = 0;
            }

            // 标记该激光已经与角色碰撞过
            laser.hasCollided = true;

            // 如果角色血量为0，游戏结束
            if (m_currentHealth == 0) {
                stopAllTimer();
                QString message = QString("Your Score is %1. Game Over!").arg(m_score);
                QMessageBox::information(this, "Game Over", message);
                return;  // 退出碰撞检测函数
            }
        }
    }

    // 遍历所有冰块
    for (Boss::Ice& ice : m_boss.ices) {
        // 如果冰块已经与角色碰撞过，跳过
        if (ice.hasCollided) {
            continue;
        }
        // 检测冰块是否与角色相交
        if (m_hero.rect.intersects(ice.rect)) {
            // 角色掉血
            m_currentHealth -= BOSS_DAMAGE;  // 每次碰撞减少20血量
            if (m_currentHealth < 0) {
                m_currentHealth = 0;
            }
            // 标记该冰块已经与角色碰撞过
            ice.hasCollided = true;
            // 如果角色血量为0，游戏结束
            if (m_currentHealth == 0) {
                stopAllTimer();
                QString message = QString("Your Score is %1. Game Over!").arg(m_score);
                QMessageBox::information(this, "Game Over", message);
                return;  // 退出碰撞检测函数
            }
        }
    }

}

void MainScene::stopAllTimer()
{
    //停止主游戏定时器
    m_timer.stop();

    //停止 BOSS 的技能定时器
    m_boss.skillTimer.stop();

    //停止激光定时器
    m_boss.laserTimer.stop();

    //停止冰块定时器
    m_boss.iceTimer.stop();

    //停止所有魔法阵的定时器
    for (QTimer* timer : m_boss.magicCircleTimers) {
        if (timer) {  // 确保指针有效
            timer->stop();
        }
    }
}

void MainScene::onSkillActivated()
{
    update();  // 强制重绘界面
}


