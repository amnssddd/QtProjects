#ifndef MUSICPLAYER_H
#define MUSICPLAYER_H

#include <QWidget>
#include <QStandardItemModel> //存储数据

#include <QTimer>
#include <QSlider>
#include <QMediaPlayer>

extern "C" {
#include "libavformat/avformat.h"
#include "libavutil/dict.h"
}

QT_BEGIN_NAMESPACE
namespace Ui {
class MusicPlayer;
}
QT_END_NAMESPACE

class MusicPlayer : public QWidget
{
    Q_OBJECT

public:
    MusicPlayer(QWidget *parent = nullptr);
    ~MusicPlayer();

    //与Slider有关的播放控制遍量
    QTimer * timer;
    int maxValue = 1000;  //设置进度条最大值为1000

    void playNextSong();
    void playPrevSong();
    void playCurrentSong(int index);
    //void musicAutoChanged(QMediaPlayer::MediaStatus status);
    void turnOnOrTurnOffVoice();
    void updateSongDuration();

    void fastForward(); //快进
    void stepBack();    //后退

    void extractAlbumArt(const QString &filePath); //设置音乐封面

private slots:
    void on_openDirBtn_clicked();
    void on_musicListView_doubleClicked(const QModelIndex &index);

    void onTimerOut();
    void playerSlider_clicked();
    void playerSlider_moved();
    void playerSlider_released();

    void on_playAndPauseBtn_clicked();

    void on_nextBtn_clicked();

    void on_prevBtn_clicked();

    void on_volumeBtn_clicked();

    void on_randomBtn_clicked();

private:
    Ui::MusicPlayer *ui;
    QStandardItemModel* m_listModel;
    QMediaPlayer* m_mediaPlayer;

    bool play_state=false;  //是否处于播放状态
    bool mute_Music=false;  //是否处于静音状态
    int currentSongIndex;   //当前播放歌曲的索引

    qint64 currentPlayTime;  //当前播放时间
};
#endif // MUSICPLAYER_H
