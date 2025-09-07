#include "pet.h"

Pet::Pet(QWidget *parent): QWidget{parent}
{
/*********************   入场   *********************/
    //加载宠物出场的所有图片资源
    for(int i = 0; i < this->appearMax; i++)
    {
        QString str = QString(":/appear/res/appear/appear_%1").arg(i+1);
        this->m_Appear_Pix.load(str);
    }

    //设置宠物的尺寸
    this->setFixedSize(this->m_Appear_Pix.width(),this->m_Appear_Pix.height());

    //创建定时器对象
    this->timer = new QTimer(this);

    //监听定时器信号
    connect(timer,&QTimer::timeout,[=](){
        QString str = QString(":/appear/res/appear/appear_%1").arg(this->appearMin++);
        this->m_Appear_Pix.load(str);
        //emit testsend();

        if(this->appearMin > this->appearMax)
        {
            this->appearMin = this ->appearMax;
        }

        //抛出自定义信号
        emit changePix();
    });
/*********************   出场   *********************/
    //加载宠物离场场的所有图片资源
    for(int i = 0; i < this->exitMax; i++)
    {
        QString str = QString(":/exit/res/exit/exit_%1").arg(i+1);
        this->m_Exit_Pix.load(str);
        // this->m_Appear_Pix.load(str);
        // emit testsend();
    }

    connect(timer,&QTimer::timeout,[=](){
        QString str = QString(":/exit/res/exit/exit_%1").arg(this->exitMin++);
        this->m_Exit_Pix.load(str);
        // this->m_Appear_Pix.load(str);
        // emit testsend();

        if(this->exitMin > this->exitMax)
        {
            this->exitMin = 1;
        }

        //抛出自定义信号
        emit changePix();
    });

}

void Pet::appearing()
{
    //启动定时器
    this->timer->start(60);  //每60ms切一张图
}

// void Pet::exiting()
// {

// }

/* 鼠标点击宠物移动窗口原理：
 * P3 = P1 - P2
 * 鼠标点击宠物时记录鼠标点击的坐标以及此时窗口左上角的坐标，并得
 * 出二者的向量P1和P2，再由向量相减得出鼠标点击点与窗口左上角
 * 两点间形成的向量P3并记录，这个为固定值
 *
 * P2' = P1' - P3
 * 在鼠标点击宠物移动过程中,由于P3为固定值，用e->globalPos()
 * 得出移动后鼠标点击的坐标P1'，再用向量相减得出移动后窗口左上角
 * 的坐标P2'，即窗口左上角的位置从P2移动到了P2'，实现窗口移动
*/

void Pet::mousePressEvent(QMouseEvent *e)
{
    //记录鼠标按下点与窗口左上角点坐标的向量
    //((QWidget*)this->parent())->frameGeometry().topLeft()  获取当前窗口左上角的坐标
    this->m_Pos = e->globalPos() - ((QWidget*)this->parent())->frameGeometry().topLeft();

    this->mouseDown = true;
}

void Pet::mouseMoveEvent(QMouseEvent *e)
{
    //在移动过程中反向获取到窗口最终移动的位置
    emit this->moving(e->globalPos() - this->m_Pos);
}

void Pet::mouseReleaseEvent(QMouseEvent *e)
{
    //鼠标释放时候 鼠标按下的状态改为假
    this->mouseDown = false;
}
