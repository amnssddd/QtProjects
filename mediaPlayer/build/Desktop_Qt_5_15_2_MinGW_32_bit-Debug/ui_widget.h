/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>
#include <customslider.h>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QGridLayout *gridLayout;
    QLabel *label;
    customslider *slider_progress;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QPushButton *openBtn;
    QSpacerItem *horizontalSpacer;
    QPushButton *playBtn;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pauseBtn;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *stopBtn;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *closeBtn;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName(QString::fromUtf8("Widget"));
        Widget->resize(718, 512);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/ICON.png"), QSize(), QIcon::Normal, QIcon::Off);
        Widget->setWindowIcon(icon);
        gridLayout = new QGridLayout(Widget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label = new QLabel(Widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        gridLayout->addWidget(label, 0, 0, 1, 1);

        slider_progress = new customslider(Widget);
        slider_progress->setObjectName(QString::fromUtf8("slider_progress"));
        slider_progress->setOrientation(Qt::Orientation::Horizontal);

        gridLayout->addWidget(slider_progress, 1, 0, 1, 1);

        widget = new QWidget(Widget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setMaximumSize(QSize(16777215, 60));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        openBtn = new QPushButton(widget);
        openBtn->setObjectName(QString::fromUtf8("openBtn"));

        horizontalLayout->addWidget(openBtn);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        playBtn = new QPushButton(widget);
        playBtn->setObjectName(QString::fromUtf8("playBtn"));

        horizontalLayout->addWidget(playBtn);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        pauseBtn = new QPushButton(widget);
        pauseBtn->setObjectName(QString::fromUtf8("pauseBtn"));

        horizontalLayout->addWidget(pauseBtn);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);

        stopBtn = new QPushButton(widget);
        stopBtn->setObjectName(QString::fromUtf8("stopBtn"));

        horizontalLayout->addWidget(stopBtn);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_4);

        closeBtn = new QPushButton(widget);
        closeBtn->setObjectName(QString::fromUtf8("closeBtn"));

        horizontalLayout->addWidget(closeBtn);


        gridLayout->addWidget(widget, 2, 0, 1, 1);


        retranslateUi(Widget);

        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QCoreApplication::translate("Widget", "Widget", nullptr));
        label->setText(QCoreApplication::translate("Widget", "\351\243\216\346\232\264\345\275\261\351\237\263", nullptr));
        openBtn->setText(QCoreApplication::translate("Widget", "\346\211\223\345\274\200", nullptr));
        playBtn->setText(QCoreApplication::translate("Widget", "\346\222\255\346\224\276", nullptr));
        pauseBtn->setText(QCoreApplication::translate("Widget", "\346\232\202\345\201\234", nullptr));
        stopBtn->setText(QCoreApplication::translate("Widget", "\345\201\234\346\255\242", nullptr));
        closeBtn->setText(QCoreApplication::translate("Widget", "\345\205\263\351\227\255\347\252\227\345\217\243", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
