#ifndef MYDIALOG_H
#define MYDIALOG_H

#include <QObject>
#include <QWidget>
#include <QDialog>
#include <QMenu>


class MyDialog:public QDialog
{
    Q_OBJECT
public:
    MyDialog(QWidget *parent = nullptr);
    ~MyDialog();

private:
    QPixmap m_screenPitcure;
    QPixmap backgroundPicture;
    bool m_isMousePressed = false;
    QPoint m_startPos,m_endPos;
    QMenu *m_screenMenu;

private:
    void clearinformation();

public:
    QRect getCapturedRect(QPoint startpos, QPoint endpos);

protected:
    void showEvent(QShowEvent *event);
    void paintEvent(QPaintEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMoveEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void contextMenuEvent(QContextMenuEvent *event);  //弹窗事件
    void keyPressEvent(QKeyEvent *event);

public:
    void slot_saveCapturedScreen();
    void slot_saveFullScreen();
};

#endif // MYDIALOG_H
