#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QIcon>
#include <QFileDialog> //文件查找对话框
#include <QPaintEvent> //绘图事件
#include <QTimer>

#include <QMediaPlayer>   //播放器
#include <QMediaPlaylist> //播放队列
#include <QVideoWidget>   //播放窗口

#include <QSlider>



QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    //与Slider有关的播放控制遍量
    QTimer * timer;
    int maxValue = 1000;  //设置进度条最大值为1000

    //视频大小随着窗口大小改变而变化
protected:
    void paintEvent(QPaintEvent* e);

private slots:

    void on_openBtn_clicked();

    void on_playBtn_clicked();

    void on_pauseBtn_clicked();

    void on_stopBtn_clicked();

    void on_closeBtn_clicked();

    void onTimeOut();

    void slider_progress_clicked();

    void slider_progress_moved();

    void slider_progress_released();

private:
    Ui::Widget *ui;

    QMediaPlayer* pPlayer;
    QMediaPlaylist* pPlayerList;
    QVideoWidget* pVideoWidget;

    bool isOpen;
};
#endif // WIDGET_H
