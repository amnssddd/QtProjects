#ifndef PET_H
#define PET_H

#include <QWidget>
#include <QPixmap>
#include <QTimer>
#include <QMouseEvent>

class Pet : public QWidget
{
    Q_OBJECT
public:
    explicit Pet(QWidget *parent = nullptr);

    /*实现出场状态到最后一张图时静止，不会重复播放，
    而离场时在离场动画退出后即退出该程序*/

    //出场和离场动画
    QPixmap m_Appear_Pix;
    QPixmap m_Exit_Pix;

    //出场离场图片下标最小值
    int appearMin = 1;
    int exitMin = 1;
    //出场离场图片下标最大值
    int appearMax = 14;
    int exitMax = 20;

    QTimer * timer;

    //出入场动画
    void appearing();

    //离场动画
    //void exiting();

    //记录分量坐标
    QPoint m_Pos;

    //重写鼠标按下事件
    void mousePressEvent(QMouseEvent *);

    //重写鼠标移动事件
    void mouseMoveEvent(QMouseEvent *);

    //重写鼠标释放事件
    void mouseReleaseEvent(QMouseEvent *);

    //鼠标按下状态
    bool mouseDown = false;

signals:
    //void testsend();

    //自定义信号 代表正在做动画切图
    void changePix();

    //自定义信号 代表拖拽后 主场景应该移动的位置
    void moving(QPoint point);
};

#endif // PET_H
