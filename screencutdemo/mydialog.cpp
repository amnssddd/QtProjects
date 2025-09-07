#include "mydialog.h"
#include <qapplication.h>
#include <QSize>
#include <QDesktopWidget>
#include <QPainter>
#include <QMouseEvent>
#include <string>
#include <math.h>
#include <QClipboard>
#include <qscreen.h>

MyDialog::MyDialog(QWidget *parent):QDialog(parent)
{
    this->setWindowFlags(this->windowFlags() | Qt::WindowStaysOnTopHint);  //设置为窗口最顶层

    m_screenMenu = new QMenu(this);
    m_screenMenu->addAction("保存截图",this,&MyDialog::slot_saveCapturedScreen);
    m_screenMenu->addAction("保存全屏截图",this,&MyDialog::slot_saveFullScreen);
}

MyDialog::~MyDialog()
{

}

void MyDialog::clearinformation()
{
    this->m_startPos = this->m_endPos = QPoint();  //将起始点和结束点相等，矩形变为一个点
}

QRect MyDialog::getCapturedRect(QPoint startpos, QPoint endpos)
{
    QRect ret;
    if(startpos.x()<endpos.x())
    {
        ret.setLeft(startpos.x());
    }
    else
    {
        ret.setLeft(endpos.x());
    }

    if(startpos.y()<endpos.y())
    {
        ret.setTop(startpos.y());
    }
    else
    {
        ret.setTop(endpos.y());
    }

    ret.setWidth(qAbs(startpos.x() - endpos.x()));
    ret.setHeight(qAbs(startpos.y() - endpos.y()));

    return ret;
}

void MyDialog::showEvent(QShowEvent *event)
{
    QSize desktopSize = QApplication::desktop()->size();  //获取整个屏幕的大小
    QScreen *pscreen = QApplication::primaryScreen();  //将主屏幕信息获取到pscreen里面
    //将整个屏幕的图像保存在m_screenPitcure里面
    m_screenPitcure = pscreen->grabWindow(QApplication::desktop()->winId(),0,0,desktopSize.width(),desktopSize.height());
    QPixmap pix(desktopSize.width(),desktopSize.height()); //创建另一个图像变量
    pix.fill((QColor(211,211,211,150)));  //将图像颜色改成浅灰色，透明度改为150

    //将这个图像画出来
    backgroundPicture = m_screenPitcure;
    QPainter painter(&backgroundPicture);
    painter.drawPixmap(0,0,pix);
}

void MyDialog::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QPen pen;
    pen.setColor(Qt::lightGray);
    pen.setWidth(1);
    painter.setPen(pen);
    painter.drawPixmap(0,0,backgroundPicture);

    //绘制鼠标移动过程中产生出的矩形
    QRect rect(getCapturedRect(m_startPos,m_endPos)); //将这两个点生成的矩形给rect
    if(rect.isValid())
    {
        painter.drawPixmap(rect.x(),rect.y(),m_screenPitcure.copy(rect));  //.copy(rect)表示原始截图的一部分
    }
}

void MyDialog::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        m_isMousePressed = true;
        m_startPos = event->pos();
    }
}

void MyDialog::mouseReleaseEvent(QMoveEvent *event)
{
    m_isMousePressed = false;
}

void MyDialog::mouseMoveEvent(QMouseEvent *event)
{
    if(m_isMousePressed)
    {
        m_endPos = event->pos(); //等于鼠标在移动过程中的位置
        update();  //产生绘图事件
    }
}

void MyDialog::contextMenuEvent(QContextMenuEvent *event)
{
    this->setCursor(Qt::ArrowCursor);  //在Qt框架中设置当前窗口或控件的光标形状为箭头形状
    m_screenMenu->exec(cursor().pos());
}

void MyDialog::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_Escape)  //判断为esc时
    {
        clearinformation(); //清空信息
        hide();
    }
    else
    {
        QDialog::keyPressEvent(event);
    }
}

void MyDialog::slot_saveCapturedScreen()  //保存图片动作被点击
{
    QClipboard *clipboard = QApplication::clipboard();
    QRect rect(getCapturedRect(m_startPos,m_endPos)); //计算起始点和结束点区域
    clipboard->setPixmap(m_screenPitcure.copy(rect)); //从原始图片中截取出后复制到剪切板中
    clearinformation();
    this->hide();
}

void MyDialog::slot_saveFullScreen()  //保存整个屏幕的图片
{
    QClipboard *clipboard = QApplication::clipboard();
    clipboard->setPixmap(m_screenPitcure);
    clearinformation();
    this->hide();
}


