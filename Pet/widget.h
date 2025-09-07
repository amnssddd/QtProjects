#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QMap>
#include <QList>
#include <QUrl>
#include <QTimer>
#include <QEvent>
#include <QMouseEvent>

class QPaintEvent;

namespace Act {
Q_NAMESPACE

enum RoleAct{
    Swing,
    Sleep,
    SayHello
};
Q_ENUM_NS(RoleAct)

}

using namespace Act;

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

public:
    void showActAnimation(RoleAct k);  //显示动作动画

protected:
    void paintEvent(QPaintEvent* event)override;

private:
    void loadRoleActRes();

private:
    QMap<RoleAct,QList<QUrl>> action_map;
    QTimer* timer;
    RoleAct cur_role_act;  //当前是什么动作
    QUrl cur_role_pix;     //当前动作图片

private:
    Ui::Widget *ui;
};

/*
class DragFilter:public QObject{

public:
    bool eventFilter(QObject* obj,QEvent* event)
    {
        auto w = dynamic_cast<QWidget*>(obj);
        if(!w)
        {
            return false;
        }
        if(event->type()==QEvent::MouseButtonPress)
        {
            auto e = dynamic_cast<QMouseEvent*>(event);
            if(e)  //如果转换成功
            {
                pos = e->pos();
            }
        }
        else if(event->type()==QEvent::MouseMove)
        {
            auto e = dynamic_cast<QMouseEvent*>(event);
            if(e)
            {
                if(e->buttons()&Qt::MouseButton::LeftButton)
                {
                    w->move(e->globalPosition().toPoint()-pos);
                }
            }
        }
        return QObject.eventFilter(obj,event);
    }
private:
    QPoint pos;
};

*/
#endif // WIDGET_H
