#include "widget.h"
#include "ui_widget.h"

#include <QDebug>
#include <QFileDialog>
#include <QMessageBox>
#include <QShortcut>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);   
    //虽然上面一行代码进行widget和ui的窗口关联，但是如果发生窗体大小变化的时候，里面的布局不会随之变化

    //快捷键开启保存(ctrl o  ctrl s)
    QShortcut *shortcutOpen = new QShortcut(QKeySequence(tr("Ctrl+O", "File|Open")), this);
    QShortcut *shortcutSave = new QShortcut(QKeySequence(tr("Ctrl+S", "File|Save")), this);
    //字体的放大和缩小
    QShortcut *shortcutZoomIn = new QShortcut(QKeySequence(tr("Ctrl+Shift+=", "File|Save")), this);  //在qt中+被认作=
    QShortcut *shortcutZoomOut = new QShortcut(QKeySequence(tr("Ctrl+Shift+-", "File|Save")), this);

    connect(shortcutOpen,&QShortcut::activated,[=](){
        on_btnOpen_clicked();
    });

    connect(shortcutSave,&QShortcut::activated,[=](){
        on_btnSave_clicked();
    });
    //字体放大
    connect(shortcutZoomIn,&QShortcut::activated,[=](){
        zoomIn();
    });
    //字体缩小
    connect(shortcutZoomOut,&QShortcut::activated,[=](){
        zoomOut();
    });

    //通过下面这行代码进行显示说明，让窗口变化时，布局极其子控件随之调整
    this->setLayout(ui->verticalLayout);
    ui->widgetBottom->setLayout(ui->horizontalLayout);

    connect(ui->comboBox, SIGNAL(currentIndexChanged(int)), this, SLOT(onCurrentIndexChanged(int)));  //字符选择栏
    connect(ui->textEdit,SIGNAL(cursorPositionChanged()), this, SLOT(onCursorPositionChanged()));     //确认光标位置
}

Widget::~Widget()
{
    delete ui;
}

void Widget::zoomIn()  //字体放大
{
    //获得TextEdit的当前字体信息
    QFont font = ui->textEdit->font();
    //获得当前字体的大小
    int fontSize = font.pointSize();
    if(fontSize == -1) return;
    //改变大小，并设置字体大小
    int newFontSize = fontSize + 1;
    font.setPointSize(newFontSize);  //将新的大小设置到font对象里面
    ui->textEdit->setFont(font);     //用font对象重新设置文本字体大小
}

void Widget::zoomOut()  //字体缩小
{
    //获得TextEdit的当前字体信息
    QFont font = ui->textEdit->font();
    //获得当前字体的大小
    int fontSize = font.pointSize();
    if(fontSize == -1) return;
    //改变大小，并设置字体大小
    int newFontSize = fontSize - 1;
    font.setPointSize(newFontSize);  //将新的大小设置到font对象里面
    ui->textEdit->setFont(font);     //用font对象重新设置文本字体大小
}

void Widget::on_btnOpen_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this,tr("Open File"),
                                                    "D:/Source/txt",
                                                    tr("Text (*.txt *.doc)"));
    ui->textEdit->clear();
    if (file.isOpen()) {
        file.close();
    }
    file.setFileName(fileName);
    if(!file.open(QIODevice::ReadWrite | QIODevice::Text)){
        qDebug() << "file open error";
    }
    else{
        this->setWindowTitle(fileName + "--记事本");

        QTextStream in(&file);
        //in.setCodec("UTF-8");
        //in.setCodec(ui->comboBox->currentText().toStdString().c_str());
        QString str = ui->comboBox->currentText();  //把QString型转化成const char *型
        const char* c_str = str.toStdString().c_str();
        in.setCodec(c_str);

        while(!in.atEnd()){
            QString context = in.readLine();
            //qDebug() << qPrintable(context);  //减去双引号“”
            //ui->textEdit->setText(context);  //会覆盖掉上一行，所以最终显示的只有文件的最后一行
            ui->textEdit->append(context);
        }
    }

}


void Widget::on_btnSave_clicked()
{
    if(!file.isOpen()){
        QString fileName = QFileDialog::getSaveFileName(this,tr("Save File"),
                                                        "D:/Source/txt/untitled.txt",
                                                        tr("Text(*.txt *.doc)"));
        file.setFileName(fileName);
        if(!file.open(QIODevice::ReadWrite | QIODevice::Truncate)){
            qDebug() << "file open error";
        }
        else{
            //写入文件
            QTextStream out(&file); // 取地址
            out.setCodec(ui->comboBox->currentText().toStdString().c_str());
            QString context = ui->textEdit->toPlainText();  //捕获用户输入的内容
            out << context;
        }
        this->setWindowTitle(fileName + "--记事本");
    }
    else{
        file.close();
        if(!file.open(QIODevice::ReadWrite | QIODevice::Truncate)){
            qDebug() << "file open error";
        }
        else{
            QTextStream out(&file); // 取地址
            out.setCodec(ui->comboBox->currentText().toStdString().c_str());
            QString context = ui->textEdit->toPlainText();  //捕获用户输入的内容
            out << context;
        }
    }
}


void Widget::on_btnClose_clicked()
{
    //关闭产生弹窗
    QMessageBox msgBox;
    int ret = QMessageBox::warning(this, tr("记事本"),
                                   tr("The document has been modified.\n"
                                      "Do you want to save your changes?"),
                                   QMessageBox::Save | QMessageBox::Discard
                                       | QMessageBox::Cancel,
                                   QMessageBox::Save);
    switch (ret) {
    case QMessageBox::Save:
        // Save was clicked
        on_btnSave_clicked();
        break;
    case QMessageBox::Discard:
        // Don't Save was clicked
        ui->textEdit->clear();
        if(file.isOpen()){
            file.close();
            this->setWindowTitle("记事本");
        }
        break;
    case QMessageBox::Cancel:
        // Cancel was clicked

        break;
    default:
        // should never be reached
        break;
    }
}

void Widget::onCurrentIndexChanged(int index)
{
    ui->textEdit->clear();
    if(file.isOpen()){
        QTextStream in(&file);
        in.setCodec(ui->comboBox->currentText().toStdString().c_str());
        file.seek(0);   //将文件光标从结尾回到开头
        while(!in.atEnd()){
            QString context = in.readLine();
            ui->textEdit->append(context);
        }
    }
}

void Widget::onCursorPositionChanged()
{
    QTextCursor cursor = ui->textEdit->textCursor();  //获取光标位置
    //qDebug() << cursor.blockNumber() + 1 << "," << cursor.columnNumber() + 1;  //行号，列号
    QString blockNum = QString::number(cursor.blockNumber() + 1);
    QString columnNum = QString::number(cursor.columnNumber() + 1);
    const QString labelMes = "行:"+blockNum + ",列:"+columnNum;
    ui->labelposition->setText(labelMes);

    //设置当前行高亮
    QList<QTextEdit::ExtraSelection> extraSelections;  //QList是一个集合
    QTextEdit::ExtraSelection ext;    //QTextEdit::ExtraSelection 是一个在 QTextEdit 中用来表示额外的文本选择和高亮的结构。

    //1.知道当前行
    ext.cursor = cursor;

    //2.颜色
    QBrush qBrush(Qt::lightGray);
    ext.format.setBackground(qBrush);
    //配置段属性：整行显示，没有这句话不行
    ext.format.setProperty(QTextFormat::FullWidthSelection, true); //整行设置

    //3.设置
    //把ext加到ext的容器中
    extraSelections.append(ext);
    ui->textEdit->setExtraSelections(extraSelections);
}

