#include "widget.h"
#include "ui_widget.h"
#include "customslider.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    this->setWindowTitle("视频播放器");

    //把 播放器对象 播放队列对象 显示视频界面对象 做出来
    pPlayer = new QMediaPlayer;          //电影放映员
    pPlayerList = new QMediaPlaylist;    //电影胶带
    //将窗口指定一个对象
    pVideoWidget = new QVideoWidget(ui->label); //电影屏幕

    //设置播放器的播放队列
    pPlayer->setPlaylist(pPlayerList);

    //设置播放器的显示窗口
    pPlayer->setVideoOutput(pVideoWidget);

    isOpen = false;  //在窗口上显示字

    /***************  设置进度条  ***************/
    ui->slider_progress->setEnabled(false);  //在未播放视频时关闭进度

    //连接信号与槽
    connect(ui->slider_progress,&customslider::customSliderClicked,this,&Widget::slider_progress_clicked);
    connect(ui->slider_progress,&customslider::sliderMoved,this,&Widget::slider_progress_moved);
    connect(ui->slider_progress,&customslider::sliderReleased,this,&Widget::slider_progress_released);


}

Widget::~Widget()
{
    delete ui;
}

void Widget::paintEvent(QPaintEvent *e)
{
    if(isOpen)
    {
        pVideoWidget->resize(ui->label->size());  //设置视频窗口大小随窗口大小变化
    }
}


void Widget::on_openBtn_clicked()
{
    //打开一个文件查找框
    //参数：父窗口 标题 当前路径 文件筛选方式  会返回找到的文件的路径，用QStringList接受
    QStringList fileNames = QFileDialog::getOpenFileNames(this,"打开心仪的MP4文件喵",
                                                          "D:/video",
                                                          "MP4(*.mp4);;"
                                                          "MP3(*.mp3);;"
                                                          "MKV(*.mkv)");
    //先清空播放队列
    pPlayerList->clear();

    foreach (QString const &str, fileNames) {   //在QStringList对象中循环
        //qDebug() << str;

        //把选中的音视频文件添加到播放队列中
        QUrl url(str);  //将Qstring类型转换为QURL类型
        pPlayerList->addMedia(url);  //参数类型为QUrl
    }

    isOpen = true;  //打开窗口时字消失
}

//播放函数
void Widget::on_playBtn_clicked()
{
    //播放
    pPlayer->play();
    pVideoWidget->resize(ui->label->size()); //确定大小

    //启用slider并设置范围
    ui->slider_progress->setEnabled(true);
    ui->slider_progress->setRange(0, maxValue);

    timer = new QTimer();
    timer->setInterval(1000);  //时间间隔为1000ms
    timer->start();
    //将timer连接至onTimerOut槽函数
    connect(timer,SIGNAL(timeout()),this,SLOT(onTimeOut()));
}

void Widget::on_pauseBtn_clicked()
{
    pPlayer->pause();
}

void Widget::on_stopBtn_clicked()
{
    pPlayer->stop();
}

void Widget::on_closeBtn_clicked()
{
    this->close();
}

/*原理：根据一定的间隔（1000ms）刷新Slider的值，
 * 这个值是根据播放器pPlayer的position（当前位置）和duration（总时长）计算得出*/

void Widget::onTimeOut()
{
    ui->slider_progress->setValue(pPlayer->position()*maxValue/pPlayer->duration());
}

void Widget::slider_progress_clicked()
{
    pPlayer->setPosition(ui->slider_progress->value()*pPlayer->duration()/maxValue);
}

void Widget::slider_progress_moved()
{
    //暂时停止计时器，在用户拖动过程中不修改slider的值
    timer->stop();
    pPlayer->setPosition(ui->slider_progress->value()*pPlayer->duration()/maxValue);
}

void Widget::slider_progress_released()
{
    //用户释放滑块后重启定时器
    timer->start();
}

