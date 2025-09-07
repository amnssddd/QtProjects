#include "widget.h"
#include "ui_widget.h"

#include <QVBoxLayout>
#include <QMouseEvent>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    scoreLabel = new QLabel(QString::number(score), this);
    hoverButton = new QPushButton("Hover over me", this);

    layout->addWidget(scoreLabel);
    layout->addWidget(hoverButton);

    connect(hoverButton, &QPushButton::clicked, this, &Widget::incrementScore);

}

Widget::~Widget()
{
    delete ui;
}

void Widget::incrementScore()
{

    score += 10;
    scoreLabel->setText(QString::number(score));
}
