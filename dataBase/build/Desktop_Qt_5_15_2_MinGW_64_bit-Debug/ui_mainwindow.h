/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QLabel *label;
    QLineEdit *namele;
    QLineEdit *authorle;
    QLineEdit *pricele;
    QPushButton *insertBtn;
    QLineEdit *delnamele;
    QPushButton *delBtn;
    QLineEdit *oldnamele;
    QLineEdit *newpricele;
    QPushButton *revBtn;
    QTableWidget *tableWidget;
    QPushButton *queryBtn;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(939, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(140, 10, 681, 51));
        QFont font;
        font.setFamily(QString::fromUtf8("\346\245\267\344\275\223"));
        font.setPointSize(18);
        label->setFont(font);
        label->setAlignment(Qt::AlignmentFlag::AlignCenter);
        namele = new QLineEdit(centralwidget);
        namele->setObjectName(QString::fromUtf8("namele"));
        namele->setGeometry(QRect(20, 80, 211, 51));
        namele->setFont(font);
        authorle = new QLineEdit(centralwidget);
        authorle->setObjectName(QString::fromUtf8("authorle"));
        authorle->setGeometry(QRect(250, 80, 211, 51));
        authorle->setFont(font);
        pricele = new QLineEdit(centralwidget);
        pricele->setObjectName(QString::fromUtf8("pricele"));
        pricele->setGeometry(QRect(480, 80, 211, 51));
        pricele->setFont(font);
        insertBtn = new QPushButton(centralwidget);
        insertBtn->setObjectName(QString::fromUtf8("insertBtn"));
        insertBtn->setGeometry(QRect(730, 80, 141, 51));
        insertBtn->setFont(font);
        delnamele = new QLineEdit(centralwidget);
        delnamele->setObjectName(QString::fromUtf8("delnamele"));
        delnamele->setGeometry(QRect(20, 160, 211, 51));
        delnamele->setFont(font);
        delBtn = new QPushButton(centralwidget);
        delBtn->setObjectName(QString::fromUtf8("delBtn"));
        delBtn->setGeometry(QRect(250, 160, 141, 51));
        delBtn->setFont(font);
        oldnamele = new QLineEdit(centralwidget);
        oldnamele->setObjectName(QString::fromUtf8("oldnamele"));
        oldnamele->setGeometry(QRect(20, 240, 211, 51));
        oldnamele->setFont(font);
        newpricele = new QLineEdit(centralwidget);
        newpricele->setObjectName(QString::fromUtf8("newpricele"));
        newpricele->setGeometry(QRect(250, 240, 211, 51));
        newpricele->setFont(font);
        revBtn = new QPushButton(centralwidget);
        revBtn->setObjectName(QString::fromUtf8("revBtn"));
        revBtn->setGeometry(QRect(490, 240, 141, 51));
        revBtn->setFont(font);
        tableWidget = new QTableWidget(centralwidget);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
        tableWidget->setGeometry(QRect(20, 320, 611, 231));
        tableWidget->setFont(font);
        queryBtn = new QPushButton(centralwidget);
        queryBtn->setObjectName(QString::fromUtf8("queryBtn"));
        queryBtn->setGeometry(QRect(670, 320, 141, 51));
        queryBtn->setFont(font);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 939, 24));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\345\233\276\344\271\246\347\256\241\347\220\206\347\263\273\347\273\237", nullptr));
        namele->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\271\246\345\220\215", nullptr));
        authorle->setText(QString());
        authorle->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\275\234\350\200\205", nullptr));
        pricele->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\273\267\346\240\274", nullptr));
        insertBtn->setText(QCoreApplication::translate("MainWindow", "\346\217\222\345\205\245\344\271\246\347\261\215", nullptr));
        delnamele->setPlaceholderText(QCoreApplication::translate("MainWindow", "\350\246\201\345\210\240\351\231\244\347\232\204\344\271\246\347\261\215", nullptr));
        delBtn->setText(QCoreApplication::translate("MainWindow", "\345\210\240\351\231\244\344\271\246\347\261\215", nullptr));
        oldnamele->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\271\246\345\220\215", nullptr));
        newpricele->setPlaceholderText(QCoreApplication::translate("MainWindow", "\346\226\260\347\232\204\344\273\267\346\240\274", nullptr));
        revBtn->setText(QCoreApplication::translate("MainWindow", "\344\277\256\346\224\271\344\271\246\347\261\215", nullptr));
        queryBtn->setText(QCoreApplication::translate("MainWindow", "\346\237\245\350\257\242\344\271\246\347\261\215", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
