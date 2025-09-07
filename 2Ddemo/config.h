#ifndef CONFIG_H
#define CONFIG_H

/**********  游戏配置数据  **********/
#define GAME_WIDTH 1136    //窗口宽度
#define GAME_HEIGHT 640    //窗口高度
#define GAME_TITLE "闯关游戏v1.0"  //标题
#define GAME_RATE 10       //屏幕刷新间隔
#define GAME_FLOORLEVEL GAME_HEIGHT-120 //地面高度

/**********  图片配置数据  **********/
#define MAP_PATH ":res/background.png"   //地图路径
#define MAP_SCROLL_SPEED 3    //地图滚动速度

/**********  角色配置数据  **********/
#define HERO_PATH ":res/hero.png"  //角色资源图片
#define HERO_WIDTH 43       //角色宽度
#define HERO_HEIGHT 80      //角色高度
#define HERO_SPEED 3        //正常移速
#define HERO_FASTERSPEED 6  //加速
#define HERO_HEALTH 200     //角色血量
#define HERO_DAMAGE 50      //角色伤害

/**********  敌人配置数据  **********/
#define ENEMY_PATH ":res/bullet.png" //敌人资源图片
#define ENEMY_SPEED 5                //敌人移动速度
#define ENEMY_NUM 25                 //敌人总数量
#define ENEMY_INTERVAL 60            //敌人出场的时间间隔
#define ENEMY_BOSSBULLET_PATH ":res/bossBullet.png"  //boss出场时敌人图片更新

/**********  爱心配置数据  **********/
#define HEART_PATH ":res/heart.png"  //爱心资源图片
#define HEART_SPEED 6                //爱心移动速度
#define HEART_NUM 5                  //爱心总数量
#define HEART_INTERVAL 1000          //爱心出场的时间间隔

/**********  子弹配置数据  **********/
#define BULLET_PATH ":res/hero_bullet.png"  //我方子弹图片
#define BULLET_RESPEED 4       //接收子弹速度
#define BULLET_SPEED 8         //子弹发射速度
#define BULLET_NUM 10          //子弹总数量（该数量表示屏幕上出现的子弹总数，并非弹匣中的数量）
#define BULLET_INTERVAL 100    //子弹发射时间间隔
#define BULLET_REINTERVAL 300  //子弹出场时间间隔

/**********  BOSS配置数据  **********/
#define BOSS_PATH ":res/boss.png"  //boss图片资源
#define BOSS_WIDTH 300             //boss宽度
#define BOSS_HEIGHT 389            //boss高度
#define BOSS_SCORE 2000             //boss出场所需分数
#define BOSS_DAMAGE 40             //boss伤害
#define BOSS_HEALTH 1000           //boss血量
#define BOSS_INTERVAL 8000         //boss攻击时间间隔

/**********  技能配置数据  **********/
//魔法阵
#define SKILL_MAGIC_PATH ":res/magic.png"  //魔法阵资源图片
#define SKILL_MAGIC_NUM  3           //魔法阵数量
#define SKILL_MAGIC_DURATION 4000    //魔法阵持续时间
//激光
#define SKILL_LASER_PATH ":res/redLaser.png"  //激光资源图片
#define SKILL_LASER_SPEED 6                   //激光移动速度
#define SKILL_LASER_INTERVAL 3000             //激光间隔时间（一次攻击发射两次）
//落冰
#define SKILL_ICE_PATH ":res/iceThorn.png"   //落冰资源图片
#define SKILL_ICE_SPEED 5                    //落冰移动速度
#define SKILL_ICE_INTERVAL 2000              //落冰间隔时间
//恢复
#define SKILL_HEALING_PATH ":res/healing.png"  //恢复资源图片
#define SKILL_HEALING_POWER 40        //恢复量
#define SKILL_HEALING_INTERVAL 2000   //恢复间隔时间（每隔2s回一次血）

#endif // CONFIG_H
