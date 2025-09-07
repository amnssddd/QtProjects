#include "MusicPlayer.h"
#include "ui_MusicPlayer.h"

#include <QFileDialog>
#include <QDirIterator>  //目录迭代器，可以遍历指定目录的所有文件
#include <QDebug>
#include <QShortcut>
#include <QRandomGenerator> //随机索引的创建

#include <QImage>
#include <QPixmap>
#include <QFile>
#include <QTemporaryFile>
//#include <QProcess>

//多线程
#include <QThreadPool>
#include <QRunnable>

MusicPlayer::MusicPlayer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MusicPlayer)
    , m_listModel(new QStandardItemModel(this))
    , m_mediaPlayer(new QMediaPlayer(this))
    , currentSongIndex(-1)  //初始化为-1，表示没有歌曲在播放
    , timer(new QTimer(this))  // 初始化 QTimer
    , currentPlayTime(0)  // 初始化当前播放时间为0
{
    ui->setupUi(this);

    this->setWindowTitle("音乐播放器 v1.1");
    this->setWindowIcon(QIcon(":res/musicPlayer.png"));
    ui->playAndPauseBtn->setIcon(QIcon(":res/pause.png"));

    ui->musicPicLabel->setPixmap(QPixmap(":/res/music.png"));


    //m_mediaPlayer->setAudioOutput(m_audioOutput);  在Qt5中无法实现
    m_mediaPlayer->setVolume(30);

    ui->musicListView->setModel(m_listModel); //将model交给视图
    ui->playSlider->setEnabled(false);   //在最开始关闭进度条功能

    //快捷键设置
    QShortcut *shortcutSpace = new QShortcut(QKeySequence(tr("Space")),this);
    QShortcut *shortcutForward = new QShortcut(QKeySequence(Qt::Key_Right),this);
    QShortcut *shortcutRewind = new QShortcut(QKeySequence(Qt::Key_Left),this);

    connect(ui->playSlider,&customslider::customSliderClicked,this,&MusicPlayer::playerSlider_clicked);
    connect(ui->playSlider,&customslider::sliderMoved,this,&MusicPlayer::playerSlider_moved);
    connect(ui->playSlider,&customslider::sliderReleased,this,&MusicPlayer::playerSlider_released);

    //connect(m_mediaPlayer,&QMediaPlayer::mediaStatusChanged,this,&MusicPlayer::musicAutoChanged);
    connect(m_mediaPlayer,&QMediaPlayer::mediaStatusChanged,this,&MusicPlayer::updateSongDuration);

    connect(timer, &QTimer::timeout, this, &MusicPlayer::onTimerOut);

    //快捷键连接
    connect(shortcutSpace,&QShortcut::activated,[=](){
        on_playAndPauseBtn_clicked();
    });
    connect(shortcutForward,&QShortcut::activated,[=](){
        fastForward();
    });
    connect(shortcutRewind,&QShortcut::activated,[=](){
        stepBack();
    });
}

MusicPlayer::~MusicPlayer()
{
    delete ui;
}

void MusicPlayer::on_openDirBtn_clicked()
{
    //打开文件夹选择对话框
    auto path = QFileDialog::getExistingDirectory(this,"选择指向的文件夹，该应用会自动提取该文件夹后缀为mp3和wav的音乐文件"
                                                  ,"D:/CloudMusic");
    if(path.isEmpty())  //点击关闭按钮
    {
        return;
    }
    //打开目录并读取里面的音乐文件
    //QDirIterator it(path,QDir::Filter::NoDotAndDotDot | QDir::Filter::AllEntries);//除了./..以外的都要
    QDirIterator it(path,{"*.mp3","*.wav"});
    while(it.hasNext())
    {
        it.next();
        auto item = new QStandardItem(it.fileName());
        //把音乐的完整路径存储起来
        item->setData(it.fileInfo().canonicalFilePath());
        //qDebug()<<it.next();
        m_listModel->appendRow(item);
    }
}


void MusicPlayer::on_musicListView_doubleClicked(const QModelIndex &index)
{
    currentSongIndex = index.row();  // 更新当前播放歌曲的索引
    auto filePath = index.data(Qt::UserRole+1).toString(); //setData 默认UserRole+1
    QUrl url =QUrl::fromLocalFile(filePath);
    m_mediaPlayer->setMedia(url);
    m_mediaPlayer->play();

    play_state = true;

    //启用slider并设置范围
    ui->playSlider->setEnabled(true);
    ui->playSlider->setRange(0,maxValue);

    /* 在进行下一首歌上一首歌操作时都会创建一个新的QTimer对象，这可能会
     * 导致内存泄露，同时会导致多个定时器同时进行，进而引发程序崩溃*/
    //timer = new QTimer();  改行代码必须省略，初始化在最开始已完成

    currentPlayTime = 0;  //重置当前播放时间
    ui->playDurLab->setText("0:00");  //重置当前时间显示

    timer->setInterval(500);
    timer->start();

    // 获取当前播放歌曲的文件名并设置到标签中
    QString songName = m_listModel->item(currentSongIndex)->text();
    ui->songNameLabel->setText(songName);

    //重置进度条
    ui->playSlider->setValue(0);

    extractAlbumArt(url.toLocalFile());

    //connect(timer,SIGNAL(timeout()),this,SLOT(onTimerOut()));  已在musicPlayer中连接
}

//需要确保m_mediaPlayer的状态是有效的，并且position()和duration()方法返回的值合理，否则程序会崩溃
void MusicPlayer::onTimerOut()
{
    if (m_mediaPlayer->state() == QMediaPlayer::PlayingState)  //确保播放器处于播放状态
    {
        currentPlayTime = m_mediaPlayer->position();
        int duration = m_mediaPlayer->duration();
        if (duration > 0)  //保证在歌曲跳转的过程中duration为有效值
        {
            ui->playSlider->setValue(currentPlayTime * maxValue / duration);

            int minutes = currentPlayTime / 60000;
            int seconds = (currentPlayTime % 60000) / 1000;
            QString timeStr = QString("%1:%2").arg(minutes).arg(seconds, 2, 10, QChar('0'));
            ui->playDurLab->setText(timeStr);

            // 检查是否接近歌曲结束
            if (currentPlayTime >= duration-1000)
            {
                playNextSong();
            }
        }
        else {
            // 如果duration无效，停止定时器
            timer->stop();
        }
    }
    else {
        // 如果播放器不在播放状态，停止定时器
        timer->stop();
    }

    /*先前的废代码，留作参考
    currentPlayTime = m_mediaPlayer->position();
    ui->playSlider->setValue(m_mediaPlayer->position()*maxValue/m_mediaPlayer->duration());
    int minutes = currentPlayTime / 60000;
    int seconds = (currentPlayTime % 60000) / 1000;
    QString timeStr = QString("%1:%2").arg(minutes).arg(seconds, 2, 10, QChar('0'));
    ui->playDurLab->setText(timeStr);
    */
}

void MusicPlayer::playerSlider_clicked()
{
    m_mediaPlayer->setPosition(ui->playSlider->value()*m_mediaPlayer->duration()/maxValue);
}

void MusicPlayer::playerSlider_moved()
{
    timer->stop();
    m_mediaPlayer->setPosition(ui->playSlider->value()*m_mediaPlayer->duration()/maxValue);
}

void MusicPlayer::playerSlider_released()
{
    timer->start();
}

void MusicPlayer::on_playAndPauseBtn_clicked()
{
    if(play_state)
    {
        m_mediaPlayer->pause();
        ui->playAndPauseBtn->setIcon(QIcon(":res/start.png"));
        ui->playAndPauseBtn->update();
        timer->stop();
    }
    else
    {
        m_mediaPlayer->play();
        ui->playAndPauseBtn->setIcon(QIcon(":res/pause.png"));
        ui->playAndPauseBtn->update();
        timer->start();
    }
    play_state = !play_state;
}


void MusicPlayer::playNextSong()
{
    if(m_listModel->rowCount()==0)
    {
        //如果播放列表为空，则不进行任何操作
        return;
    }
    currentSongIndex++;
    if(currentSongIndex >= m_listModel->rowCount())
    {
        //如果当前索引超出范围，则重置为第一首歌曲
        currentSongIndex = 0;
    }

    currentPlayTime = 0;  // 重置当前播放时间
    ui->playDurLab->setText("0:00");  // 重置当前时间显示

    playCurrentSong(currentSongIndex);
}

void MusicPlayer::playPrevSong()
{
    if(m_listModel->rowCount()==0)
    {
        //如果播放列表为空，则不进行任何操作
        return;
    }
    if(currentSongIndex == 0)
    {
        //如果当前索引为第一首，则重置为最后一首歌曲
        currentSongIndex = m_listModel->rowCount() - 1;
    }
    else
    {
        //如果不是第一首，则索引减一，指向上一首歌曲
        currentSongIndex--;
    }

    currentPlayTime = 0;  // 重置当前播放时间
    ui->playDurLab->setText("0:00");  // 重置当前时间显示

    playCurrentSong(currentSongIndex);
}

//直接将双击函数里的内容复制粘贴过来，直接引用里面的内容用于歌曲的下一首和上一首，易于理解的同时避免间接引用
void MusicPlayer::playCurrentSong(int index)
{
    currentSongIndex = index;  // 更新当前播放歌曲的索引
    auto filePath = m_listModel->item(currentSongIndex)->data(Qt::UserRole+1).toString(); // setData 默认UserRole+1
    QUrl url = QUrl::fromLocalFile(filePath);
    m_mediaPlayer->setMedia(url);
    m_mediaPlayer->play();

    play_state = true;  //此时为播放音乐状态

    // 启用slider并设置范围
    ui->playSlider->setEnabled(true);
    ui->playSlider->setRange(0,maxValue);

    currentPlayTime = 0;  // 重置当前播放时间
    ui->playDurLab->setText("0:00");  // 重置当前时间显示

    timer->setInterval(500);
    timer->start();  // 启动定时器

    // 获取当前播放歌曲的文件名并设置到标签中
    QString songName = m_listModel->item(currentSongIndex)->text();
    ui->songNameLabel->setText(songName);

    // 重置进度条
    ui->playSlider->setValue(0);

    //获取音频封面
    extractAlbumArt(url.toLocalFile());
}

/*
 * 当 歌曲播放结束时 m_mediaPlayer->duration() 返回值为 0，
 * 定时器会被停止，导致进度条和时间显示停止更新,所以弃用该函数
void MusicPlayer::musicAutoChanged(QMediaPlayer::MediaStatus status)  //当前歌曲播完进行下一曲操作
{
    if (status == QMediaPlayer::EndOfMedia) {
        playNextSong();
    }
}
*/

void MusicPlayer::turnOnOrTurnOffVoice()
{
    if(!mute_Music)
    {
        m_mediaPlayer->setVolume(30);
    }
    else
    {
        m_mediaPlayer->setVolume(0);
    }
}

void MusicPlayer::updateSongDuration()  //显示歌曲总时长
{
    if(play_state)
    {
        qint64 duration = m_mediaPlayer->duration();  //返回当前歌曲的持续时间
        int minutes = duration / 60000;
        int seconds = (duration % 60000) / 1000;

        //将歌曲的时长从毫秒转换为“分钟:秒”
        QString durationStr = QString("%1:%2").arg(minutes).arg(seconds,2,10,QChar('0'));
        ui->durationLab->setText(durationStr);

        //onTimerOut();  代码冗余
    }
}

void MusicPlayer::fastForward()  //快进
{
    int duration = m_mediaPlayer->duration();
    if(m_mediaPlayer->state() == QMediaPlayer::PlayingState)
    {
        qint64 currentPosition = m_mediaPlayer->position();
        qint64 newPosition;
        if(currentPosition >= duration - 5000){    //距离音乐结束在5s以内
            newPosition = duration - 2000;  //直接跳到距1s结束处，避免跳跃过多直接卡死
        }
        else{
            newPosition = currentPosition + 5000;  //快进5s
        }
        m_mediaPlayer->setPosition(newPosition);
    }
}

void MusicPlayer::stepBack()  //后退
{
    if(m_mediaPlayer->state() == QMediaPlayer::PlayingState)
    {
        qint64 currentPosition = m_mediaPlayer->position();
        qint64 newPosition = currentPosition - 5000;  //后退5s
        m_mediaPlayer->setPosition(newPosition);
    }
}

//设置音乐封面（采用多线程形式，单线程会造成资源抢占导致进度条有时候不能正常运行）
class AlbumArtLoader : public QRunnable
{
public:
    AlbumArtLoader(const QString &filePath, QLabel *label) : filePath(filePath), label(label) {}

    void run() override
    {
        AVFormatContext *formatContext = nullptr;
        if (avformat_open_input(&formatContext, filePath.toStdString().c_str(), nullptr, nullptr) != 0 || formatContext == nullptr) {
            qDebug() << "Failed to open input file.";
            QMetaObject::invokeMethod(label, [this]() {
                this->label->setPixmap(QPixmap(":/res/music.png"));
            }, Qt::AutoConnection);
            return;
        }

        if (avformat_find_stream_info(formatContext, nullptr) < 0) {
            qDebug() << "Failed to find stream information.";
            avformat_close_input(&formatContext);
            QMetaObject::invokeMethod(label, [this]() {
                this->label->setPixmap(QPixmap(":/res/music.png"));
            }, Qt::AutoConnection);
            return;
        }

        QImage albumArt;
        for (int i = 0; i < formatContext->nb_streams; ++i) {
            if (formatContext->streams[i]->disposition & AV_DISPOSITION_ATTACHED_PIC) {
                AVPacket pkt = formatContext->streams[i]->attached_pic;
                albumArt = QImage::fromData((uchar*)pkt.data, pkt.size);
                break;
            }
        }

        avformat_close_input(&formatContext);

        if (!albumArt.isNull()) {
            QImage scaledImage = albumArt.scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            QMetaObject::invokeMethod(label, [this, scaledImage]() {
                this->label->setPixmap(QPixmap::fromImage(scaledImage));
            }, Qt::AutoConnection);
        } else {
            QMetaObject::invokeMethod(label, [this]() {
                this->label->setPixmap(QPixmap(":/res/music.png"));
            }, Qt::AutoConnection);
        }
    }

private:
    QString filePath;
    QLabel *label;
};


void MusicPlayer::extractAlbumArt(const QString &filePath)
{
    /*单线程源码，现舍去
    AVFormatContext *formatContext = nullptr;
    if (avformat_open_input(&formatContext, filePath.toStdString().c_str(), nullptr, nullptr) != 0 || formatContext == nullptr) {
        qDebug() << "Failed to open input file.";
        return;
    }
    if (avformat_find_stream_info(formatContext, nullptr) < 0) {
        qDebug() << "Failed to find stream information.";
        avformat_close_input(&formatContext);
        return;
    }
    QImage albumArt;
    for (int i = 0; i < formatContext->nb_streams; ++i) {
        if (formatContext->streams[i]->disposition & AV_DISPOSITION_ATTACHED_PIC) {
            AVPacket pkt = formatContext->streams[i]->attached_pic;
            albumArt = QImage::fromData((uchar*)pkt.data, pkt.size);
            break;
        }
    }
    avformat_close_input(&formatContext);
    if (!albumArt.isNull()) {
        // 将图片大小限制为150x150
        QImage scaledImage = albumArt.scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        ui->musicPicLabel->setPixmap(QPixmap::fromImage(scaledImage));
    } else {
        ui->musicPicLabel->setPixmap(QPixmap(":/res/music.png"));
    }
    */

    // 使用QThreadPool和QRunnable异步加载图片（多线程）
    AlbumArtLoader *loader = new AlbumArtLoader(filePath, ui->musicPicLabel);
    QThreadPool::globalInstance()->start(loader);
}

void MusicPlayer::on_nextBtn_clicked()
{
    playNextSong();
}


void MusicPlayer::on_prevBtn_clicked()
{
    playPrevSong();
}


void MusicPlayer::on_volumeBtn_clicked()
{
    if(!play_state) //未播放音乐情况下直接跳过
    {
        return;
    }

    if(!mute_Music)  //如果当前未处于静音状态
    {
        ui->volumeBtn->setIcon(QIcon(":res/muteSound.png"));
        ui->volumeBtn->update();
        mute_Music = true;
    }
    else
    {
        ui->volumeBtn->setIcon(QIcon(":res/sound.png"));
        ui->volumeBtn->update();
        mute_Music = false;
    }

    turnOnOrTurnOffVoice();
}


void MusicPlayer::on_randomBtn_clicked()
{
    if(m_listModel->rowCount() == 0)
    {
        return;
    }

    // 生成一个随机索引
    int randomIndex = QRandomGenerator::global()->bounded(m_listModel->rowCount());

    // 播放随机选择的歌曲
    playCurrentSong(randomIndex);
}

