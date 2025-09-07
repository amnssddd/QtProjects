/********************************************************************************
** Form generated from reading UI file 'MusicPlayer.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MUSICPLAYER_H
#define UI_MUSICPLAYER_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <customslider.h>

QT_BEGIN_NAMESPACE

class Ui_MusicPlayer
{
public:
    QVBoxLayout *verticalLayout;
    QListView *musicListView;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout_3;
    QSpacerItem *horizontalSpacer_3;
    QLabel *musicPicLabel;
    QSpacerItem *horizontalSpacer_4;
    QLabel *songNameLabel;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer;
    QLabel *playDurLab;
    QLabel *label;
    QLabel *durationLab;
    QSpacerItem *horizontalSpacer_2;
    customslider *playSlider;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QPushButton *openDirBtn;
    QPushButton *prevBtn;
    QPushButton *playAndPauseBtn;
    QPushButton *nextBtn;
    QPushButton *volumeBtn;
    QPushButton *randomBtn;

    void setupUi(QWidget *MusicPlayer)
    {
        if (MusicPlayer->objectName().isEmpty())
            MusicPlayer->setObjectName(QString::fromUtf8("MusicPlayer"));
        MusicPlayer->resize(416, 671);
        MusicPlayer->setStyleSheet(QString::fromUtf8("QPushButton\n"
"{\n"
"        min-width:45px;\n"
"        min-height:45px;\n"
"        max-width:45px;\n"
"        max-height:45px;\n"
"\n"
"        border:none\n"
"}\n"
"QPushButton:hover\n"
"{\n"
"        background-color:rgb(220,220,220);\n"
"}"));
        verticalLayout = new QVBoxLayout(MusicPlayer);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        musicListView = new QListView(MusicPlayer);
        musicListView->setObjectName(QString::fromUtf8("musicListView"));
        musicListView->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);

        verticalLayout->addWidget(musicListView);

        widget_2 = new QWidget(MusicPlayer);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        horizontalLayout_3 = new QHBoxLayout(widget_2);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalSpacer_3 = new QSpacerItem(101, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);

        musicPicLabel = new QLabel(widget_2);
        musicPicLabel->setObjectName(QString::fromUtf8("musicPicLabel"));
        musicPicLabel->setMinimumSize(QSize(150, 150));
        musicPicLabel->setMaximumSize(QSize(150, 150));

        horizontalLayout_3->addWidget(musicPicLabel);

        horizontalSpacer_4 = new QSpacerItem(101, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_4);


        verticalLayout->addWidget(widget_2);

        songNameLabel = new QLabel(MusicPlayer);
        songNameLabel->setObjectName(QString::fromUtf8("songNameLabel"));
        songNameLabel->setTextFormat(Qt::TextFormat::AutoText);
        songNameLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(songNameLabel);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        playDurLab = new QLabel(MusicPlayer);
        playDurLab->setObjectName(QString::fromUtf8("playDurLab"));

        horizontalLayout_2->addWidget(playDurLab);

        label = new QLabel(MusicPlayer);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_2->addWidget(label);

        durationLab = new QLabel(MusicPlayer);
        durationLab->setObjectName(QString::fromUtf8("durationLab"));

        horizontalLayout_2->addWidget(durationLab);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout_2);

        playSlider = new customslider(MusicPlayer);
        playSlider->setObjectName(QString::fromUtf8("playSlider"));
        playSlider->setStyleSheet(QString::fromUtf8("QSlider::groove:horizontal\n"
"{\n"
"            height: 12px;\n"
"                left: 0px;\n"
"                right: 0px;\n"
"                border:0px;\n"
"            border-radius:6px;\n"
"                background:rgba(0,0,0,50);\n"
"}\n"
"\n"
"QSlider::handle:horizontal\n"
"{\n"
"        width:  20px;\n"
"                height: 20px;\n"
"                margin-top: -4px;\n"
"                margin-left: 0px;\n"
"                margin-bottom: -4px;\n"
"                margin-right: 0px;\n"
"                border-image:url(:res/slider.png);\n"
"}\n"
"\n"
"QSlider::sub-page:horizontal\n"
"{\n"
"        background:rgba(80,166,234,1);\n"
"}"));
        playSlider->setOrientation(Qt::Orientation::Horizontal);

        verticalLayout->addWidget(playSlider);

        widget = new QWidget(MusicPlayer);
        widget->setObjectName(QString::fromUtf8("widget"));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        openDirBtn = new QPushButton(widget);
        openDirBtn->setObjectName(QString::fromUtf8("openDirBtn"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/res/floderOpen.png"), QSize(), QIcon::Normal, QIcon::Off);
        openDirBtn->setIcon(icon);

        horizontalLayout->addWidget(openDirBtn);

        prevBtn = new QPushButton(widget);
        prevBtn->setObjectName(QString::fromUtf8("prevBtn"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/res/back.png"), QSize(), QIcon::Normal, QIcon::Off);
        prevBtn->setIcon(icon1);

        horizontalLayout->addWidget(prevBtn);

        playAndPauseBtn = new QPushButton(widget);
        playAndPauseBtn->setObjectName(QString::fromUtf8("playAndPauseBtn"));

        horizontalLayout->addWidget(playAndPauseBtn);

        nextBtn = new QPushButton(widget);
        nextBtn->setObjectName(QString::fromUtf8("nextBtn"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/res/next.png"), QSize(), QIcon::Normal, QIcon::Off);
        nextBtn->setIcon(icon2);

        horizontalLayout->addWidget(nextBtn);

        volumeBtn = new QPushButton(widget);
        volumeBtn->setObjectName(QString::fromUtf8("volumeBtn"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/res/sound.png"), QSize(), QIcon::Normal, QIcon::Off);
        volumeBtn->setIcon(icon3);

        horizontalLayout->addWidget(volumeBtn);

        randomBtn = new QPushButton(widget);
        randomBtn->setObjectName(QString::fromUtf8("randomBtn"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/res/random.png"), QSize(), QIcon::Normal, QIcon::Off);
        randomBtn->setIcon(icon4);

        horizontalLayout->addWidget(randomBtn);


        verticalLayout->addWidget(widget);


        retranslateUi(MusicPlayer);

        QMetaObject::connectSlotsByName(MusicPlayer);
    } // setupUi

    void retranslateUi(QWidget *MusicPlayer)
    {
        MusicPlayer->setWindowTitle(QCoreApplication::translate("MusicPlayer", "MusicPlayer", nullptr));
        musicPicLabel->setText(QString());
        songNameLabel->setText(QCoreApplication::translate("MusicPlayer", "\346\255\214\346\233\262\345\220\215\347\247\260", nullptr));
        playDurLab->setText(QCoreApplication::translate("MusicPlayer", "0:00", nullptr));
        label->setText(QCoreApplication::translate("MusicPlayer", "/", nullptr));
        durationLab->setText(QCoreApplication::translate("MusicPlayer", "0:00", nullptr));
        openDirBtn->setText(QString());
        prevBtn->setText(QString());
        playAndPauseBtn->setText(QString());
        nextBtn->setText(QString());
        volumeBtn->setText(QString());
        randomBtn->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MusicPlayer: public Ui_MusicPlayer {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MUSICPLAYER_H
