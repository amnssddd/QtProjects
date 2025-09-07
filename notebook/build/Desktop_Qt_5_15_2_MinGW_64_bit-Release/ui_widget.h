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
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QWidget *layoutWidget;
    QVBoxLayout *verticalLayout;
    QWidget *widgetButton;
    QWidget *layoutWidget1;
    QHBoxLayout *hLayoutButtons;
    QPushButton *btnOpen;
    QPushButton *btnSave;
    QPushButton *btnClose;
    QSpacerItem *horizontalSpacer;
    QTextEdit *textEdit;
    QWidget *widgetBottom;
    QWidget *layoutWidget2;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_2;
    QLabel *labelposition;
    QComboBox *comboBox;
    QSpacerItem *horizontalSpacer_3;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName(QString::fromUtf8("Widget"));
        Widget->resize(800, 600);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/icon/note.png"), QSize(), QIcon::Normal, QIcon::Off);
        Widget->setWindowIcon(icon);
        layoutWidget = new QWidget(Widget);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(0, 0, 801, 571));
        verticalLayout = new QVBoxLayout(layoutWidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        widgetButton = new QWidget(layoutWidget);
        widgetButton->setObjectName(QString::fromUtf8("widgetButton"));
        widgetButton->setMinimumSize(QSize(0, 60));
        widgetButton->setStyleSheet(QString::fromUtf8("background-color: rgb(70, 70, 70);"));
        layoutWidget1 = new QWidget(widgetButton);
        layoutWidget1->setObjectName(QString::fromUtf8("layoutWidget1"));
        layoutWidget1->setGeometry(QRect(10, 0, 731, 61));
        hLayoutButtons = new QHBoxLayout(layoutWidget1);
        hLayoutButtons->setObjectName(QString::fromUtf8("hLayoutButtons"));
        hLayoutButtons->setContentsMargins(0, 0, 0, 0);
        btnOpen = new QPushButton(layoutWidget1);
        btnOpen->setObjectName(QString::fromUtf8("btnOpen"));
        btnOpen->setMinimumSize(QSize(40, 40));
        btnOpen->setStyleSheet(QString::fromUtf8("QPushButton  { border-image: url(:/icon/o1.png);}\n"
" QPushButton:hover  {border-image: url(:/icon/o2.png);}\n"
" QPushButton:pressed  {border-image: url(:/icon/o3.png);}\n"
"\n"
""));

        hLayoutButtons->addWidget(btnOpen);

        btnSave = new QPushButton(layoutWidget1);
        btnSave->setObjectName(QString::fromUtf8("btnSave"));
        btnSave->setMinimumSize(QSize(45, 45));
        btnSave->setStyleSheet(QString::fromUtf8("QPushButton  { border-image: url(:/icon/s1.png);}\n"
" QPushButton:hover  {border-image: url(:/icon/s2.png);}\n"
" QPushButton:pressed  {border-image: url(:/icon/s3.png);}\n"
"\n"
""));

        hLayoutButtons->addWidget(btnSave);

        btnClose = new QPushButton(layoutWidget1);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        btnClose->setMinimumSize(QSize(45, 45));
        btnClose->setStyleSheet(QString::fromUtf8("QPushButton  { border-image: url(:/icon/c1.png);}\n"
" QPushButton:hover  {border-image: url(:/icon/c2.png);}\n"
" QPushButton:pressed  {border-image: url(:/icon/c3.png);}\n"
"\n"
""));

        hLayoutButtons->addWidget(btnClose);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hLayoutButtons->addItem(horizontalSpacer);


        verticalLayout->addWidget(widgetButton);

        textEdit = new QTextEdit(layoutWidget);
        textEdit->setObjectName(QString::fromUtf8("textEdit"));

        verticalLayout->addWidget(textEdit);

        widgetBottom = new QWidget(layoutWidget);
        widgetBottom->setObjectName(QString::fromUtf8("widgetBottom"));
        widgetBottom->setMinimumSize(QSize(0, 45));
        widgetBottom->setStyleSheet(QString::fromUtf8("background-color: rgb(70, 70, 70);"));
        layoutWidget2 = new QWidget(widgetBottom);
        layoutWidget2->setObjectName(QString::fromUtf8("layoutWidget2"));
        layoutWidget2->setGeometry(QRect(20, 0, 731, 43));
        horizontalLayout = new QHBoxLayout(layoutWidget2);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        labelposition = new QLabel(layoutWidget2);
        labelposition->setObjectName(QString::fromUtf8("labelposition"));

        horizontalLayout->addWidget(labelposition);

        comboBox = new QComboBox(layoutWidget2);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName(QString::fromUtf8("comboBox"));
        comboBox->setMinimumSize(QSize(80, 0));
        comboBox->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout->addWidget(comboBox);

        horizontalSpacer_3 = new QSpacerItem(20, 20, QSizePolicy::Policy::Fixed, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);


        verticalLayout->addWidget(widgetBottom);


        retranslateUi(Widget);

        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QCoreApplication::translate("Widget", "\351\230\277\345\274\245\350\257\272\346\226\257\350\256\260\344\272\213\346\234\254", nullptr));
        btnOpen->setText(QString());
        btnSave->setText(QString());
        btnClose->setText(QString());
        labelposition->setText(QCoreApplication::translate("Widget", "\350\241\214:1,\345\210\227:1", nullptr));
        comboBox->setItemText(0, QCoreApplication::translate("Widget", "UTF-8", nullptr));
        comboBox->setItemText(1, QCoreApplication::translate("Widget", "UTF-16", nullptr));
        comboBox->setItemText(2, QCoreApplication::translate("Widget", "GBK", nullptr));
        comboBox->setItemText(3, QCoreApplication::translate("Widget", "ANSI", nullptr));
        comboBox->setItemText(4, QCoreApplication::translate("Widget", "GB2312", nullptr));

    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
