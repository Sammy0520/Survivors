#include "StartWindow.h"
#include <QPainter>
#include <QAudioOutput>
#include <QMediaPlayer>

StartWindow::StartWindow(QWidget *parent) : QWidget(parent) {
    this->setFixedSize(814, 608);
    this->setWindowTitle("类幸存者");

    // QMediaPlayer* music = new QMediaPlayer(this);  // 定义全局变量
    // QAudioOutput* audioOutput = new QAudioOutput(this);
    // music->setSource(QUrl("qrc:/res/music.wav"));
    // //music->play();

    // if (music->isAvailable()) {
    //     //music->setVolume(50);  // 设置音量，范围 0-100
    //     music->setAudioOutput(audioOutput);  // 将 QMediaPlayer 与 QAudioOutput 关联
    //     audioOutput->setVolume(0.5);
    //     music->play();  // 开始播放音乐
    // } else {
    //     qDebug() << "QMediaPlayer is not available";
    // }

    QPushButton *startButton = new QPushButton(this);
    startButton->setFixedSize(250, 80);

    // 设置按钮图标
    QIcon startIcon(":/res/Start.png"); // 假设你有一个 start_button.png 图片
    startButton->setIcon(startIcon);
    startButton->setIconSize(QSize(250, 80));
    // QPushButton *startButton = new QPushButton("START", this);
    // startButton->setFixedSize(200, 50);
    // startButton->setStyleSheet(
    //     "QPushButton {"
    //     "    background-color: #4CAF50; /* 按钮背景颜色 */"
    //     "    color: white; /* 文字颜色 */"
    //     "    border: none; /* 无边框 */"
    //     "    font-family: Arial; /* 字体类型 */"
    //     "    font-size: 24px; /* 字体大小 */"
    //     "    padding: 10px 20px; /* 内边距 */"
    //     "    border-radius: 12px; /* 圆角大小 */"
    //     "}"
    //     "QPushButton:hover {"
    //     "    background-color: #45a033; /* 鼠标悬停时的背景颜色 */"
    //     "}"
    //     "QPushButton:pressed {"
    //     "    background-color: #3e8e41; /* 按钮被按下时的背景颜色 */"
    //     "}"
    //     );

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(startButton);
    layout->setAlignment(Qt::AlignHCenter); // 水平居中

    layout->setContentsMargins(0, 450, 0, 0); // 设置底部边距
    connect(startButton, &QPushButton::clicked, this, &StartWindow::startGame);
}

void StartWindow::paintEvent(QPaintEvent *event) {
    QWidget::paintEvent(event);
    QPixmap background(":/res/start.jpg");
    QPainter painter(this);
    painter.drawPixmap(0, 0, background.scaled(this->size(), Qt::KeepAspectRatio));
}
