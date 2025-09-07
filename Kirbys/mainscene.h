#ifndef MAINSCENE_H
#define MAINSCENE_H

#include <pet.h>
#include <QWidget>
#include <QMap>
#include <QList>
#include <QUrl>
#include <QTimer>
#include <QEvent>
#include <QMenu>
#include <QContextMenuEvent>

class QPaintEvent;

namespace Act {
Q_NAMESPACE

enum RoleAct{
    dance,
    eat,
    play,
    query,
    roll,
    sleep
};
Q_ENUM_NS(RoleAct)

}

using namespace Act;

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

public:
    //宠物对象的指针
    Pet * m_pet;

    bool imageState = false;

    bool exitState = false;

    void showActAnimation(RoleAct k);  //显示动作动画

    void paintEvent(QPaintEvent* event)override;  //重写绘画事件

    void contextMenuEvent(QContextMenuEvent* event);  //重写上下文菜单事件

    void loadRoleActRes();

    void initMenu();

public:
    QMap<RoleAct,QList<QUrl>> action_map;
    QTimer* timer;
    RoleAct cur_role_act;  //当前是什么动作
    QUrl cur_role_pix;     //当前动作图片
    QPoint m_Auto_Pos;     //自动移动位置
    QMenu*  menu;          //定义一个菜单
    //QPixmap pixm;

private:
    Ui::MainScene *ui;

public slots:
    void onMenuTriggered(QAction* action); //创建一个槽函数

    //void testRec();
};
#endif // MAINSCENE_H
