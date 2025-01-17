#include "SelectCharacter.h"
#include "ShopWindow.h"
#include "global.h"
#include "mainwindow.h"
#include <QPainter>
#include <QIcon>
#include <QGraphicsTextItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsProxyWidget>
#include <QToolButton>
#include <QAudioOutput>
#include <QMediaPlayer>

#include <fstream>
#include <iostream>

SelectCharacterWindow::SelectCharacterWindow(QWidget *parent) :QWidget(parent) {
    loadGlobalValues();

    this->setFixedSize(814, 608);
    this->setWindowTitle("角色选择");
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

    QGraphicsScene* scene = new QGraphicsScene(this);

    // 添加背景图片
    QPixmap background(":/res/select.jpg");
    QGraphicsPixmapItem* backgroundItem = new QGraphicsPixmapItem(background);
    backgroundItem->setPos(0, 0);
    scene->addItem(backgroundItem);

    // 添加金币数文本
    QGraphicsTextItem* text1 = scene->addText("金币数", QFont("FangSong", 16, QFont::Bold));
    text1->setPlainText(QString("金币数: %1").arg(getGlobalCoins()));
    text1->setPos(20, 10);
    text1->setDefaultTextColor(Qt::black);

    QGraphicsTextItem* text2 = scene->addText("额外血量", QFont("FangSong", 16, QFont::Bold));
    text2->setPlainText(QString("额外血量: %1").arg(getElives()));
    text2->setPos(20, 35);
    text2->setDefaultTextColor(Qt::black);

    QGraphicsTextItem* text3 = scene->addText("额外速度", QFont("FangSong", 16, QFont::Bold));
    text3->setPlainText(QString("额外速度: %1").arg(getEspeed()));
    text3->setPos(220, 35);
    text3->setDefaultTextColor(Qt::black);

    QGraphicsTextItem* text4 = scene->addText("额外攻击力", QFont("FangSong", 16, QFont::Bold));
    text4->setPlainText(QString("额外攻击力: %1").arg(getEattack()));
    text4->setPos(420, 35);
    text4->setDefaultTextColor(Qt::black);

    QGraphicsTextItem* text5 = scene->addText("复活次数", QFont("FangSong", 16, QFont::Bold));
    text5->setPlainText(QString("复活次数: %1").arg(getRevive()));
    text5->setPos(20, 60);
    text5->setDefaultTextColor(Qt::black);

    QGraphicsTextItem* text6 = scene->addText("武器范围", QFont("FangSong", 16, QFont::Bold));
    text6->setPlainText(QString("武器范围: %1").arg(getWeaponRange()));
    text6->setPos(220, 60);
    text6->setDefaultTextColor(Qt::black);

    QGraphicsTextItem* text7 = scene->addText("额外武器持续", QFont("FangSong", 16, QFont::Bold));
    text7->setPlainText(QString("额外武器持续: %1").arg(getLastTime()));
    text7->setPos(420, 60);
    text7->setDefaultTextColor(Qt::black);

    // 创建角色选择按钮
    QPushButton *character1Button = new QPushButton();
    QPushButton *character2Button = new QPushButton();
    QPushButton *character3Button = new QPushButton();
    character1Button->setFixedSize(200, 60);
    character2Button->setFixedSize(200, 60);
    character3Button->setFixedSize(200, 60);
    QIcon character1Icon(":/res/button.png");
    character1Button->setIcon(character1Icon);
    character2Button->setIcon(character1Icon);
    character3Button->setIcon(character1Icon);
    character1Button->setIconSize(QSize(200, 60));
    character2Button->setIconSize(QSize(200, 60));
    character3Button->setIconSize(QSize(200, 60));
    character1Button->setStyleSheet("QPushButton { border: none; background: transparent; color: white; font: 24px Arial; }"
                                    "QPushButton:hover { icon: url(:/res/button_hover.png); }");
    character2Button->setStyleSheet(character1Button->styleSheet());
    character3Button->setStyleSheet(character1Button->styleSheet());

    // 创建商店按钮
    QPushButton *shopButton = new QPushButton();
    shopButton->setFixedSize(70, 70);
    QIcon shopIcon(":/res/shop.png"); // 假设你有一个 start_button.png 图片
    shopButton->setIcon(shopIcon);
    shopButton->setIconSize(QSize(70, 70));
    shopButton->setStyleSheet("QPushButton { border: none; background: transparent; }"
                              "QPushButton:hover { icon: url(:/res/shop_hover.png); }");

    //创建读档按钮
    QPushButton *readButton = new QPushButton();
    readButton->setFixedSize(70, 70);
    QIcon readIcon(":/res/read.png"); // 假设你有一个 start_button.png 图片
    readButton->setIcon(readIcon);
    readButton->setIconSize(QSize(70, 70));
    readButton->setStyleSheet("QPushButton { border: none; background: transparent; }"
                              "QPushButton:hover { icon: url(:/res/read_hover.png); }");

    // 将按钮添加到场景中
    QGraphicsProxyWidget* proxy1 = scene->addWidget(character1Button);
    QGraphicsProxyWidget* proxy2 = scene->addWidget(character2Button);
    QGraphicsProxyWidget* proxy3 = scene->addWidget(character3Button);
    QGraphicsProxyWidget* proxyShop = scene->addWidget(shopButton);
    QGraphicsProxyWidget* proxyRead = scene->addWidget(readButton);

    // 设置按钮位置
    proxy1->setPos(50, 500);
    proxy2->setPos(300, 500);
    proxy3->setPos(550, 500);
    proxyShop->setPos(730, 15);
    proxyRead->setPos(655, 15);

    // 连接按钮的点击信号
    connect(character1Button, &QPushButton::clicked, this, [this](){
        this->close();
        MainWindow* mainWindow = new MainWindow(nullptr, 1);
        mainWindow->show();
        //emit characterSelected(1);
    });
    connect(character2Button, &QPushButton::clicked, this, [this](){
        this->close();
        MainWindow* mainWindow = new MainWindow(nullptr, 2);
        mainWindow->show();
        //emit characterSelected(2);
    });
    connect(character3Button, &QPushButton::clicked, this, [this](){
        this->close();
        MainWindow* mainWindow = new MainWindow(nullptr, 3);
        mainWindow->show();
        //emit characterSelected(3);
    });
    // connect(shopButton, &QPushButton::clicked, this, [](){
    //     ShopWindow *shopWindow = new ShopWindow();
    //     shopWindow->show();
    // });
    connect(shopButton, &QPushButton::clicked, this, [this, scene, text1, text2, text3, text4, text5, text6, text7](){
        ShopWindow *shopWindow = new ShopWindow();
        connect(shopWindow, &ShopWindow::updateGlobalInfo, this, [this, scene, text1, text2, text3, text4, text5, text6, text7](){
            updateGlobalInfo(text1, text2, text3, text4, text5, text6, text7);
            scene->update();
        });
        shopWindow->show();
    });
    connect(readButton, &QPushButton::clicked, this, [this](){
        const std::string SAVE_FILE_PATH = "game_state.txt";

        std::ifstream inFile(SAVE_FILE_PATH);
        if (inFile.is_open()) {
            int valid;
            inFile >> valid; // 读取文件中的第一个数据
            inFile.close();

            if (valid == 1) {
                // 文件存在且第一个数据为1，执行相应操作
                this->close();
                MainWindow* mainWindow = new MainWindow(nullptr, 4);
                mainWindow->show();
            } else {
                return;
            }
        }else{
            return;
        }
    });

    // 创建 QGraphicsView 并设置场景
    QGraphicsView* view = new QGraphicsView(scene, this);
    view->setSceneRect(0, 0, 814, 610);
    view->setFixedSize(814, 610);
    view->show();

    // 设置布局
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    setLayout(layout);
}


void SelectCharacterWindow::paintEvent(QPaintEvent *event) {
    QWidget::paintEvent(event);
    QPixmap background(":/res/select.jpg");
    QPainter painter(this);
    painter.drawPixmap(0, 0, background.scaled(this->size(), Qt::KeepAspectRatio));
}


void SelectCharacterWindow::updateGlobalInfo(QGraphicsTextItem* text1, QGraphicsTextItem* text2, QGraphicsTextItem* text3, QGraphicsTextItem* text4, QGraphicsTextItem* text5, QGraphicsTextItem* text6, QGraphicsTextItem* text7) {
    text1->setPlainText(QString("金币数: %1").arg(getGlobalCoins()));
    text2->setPlainText(QString("额外生命数: %1").arg(getElives()));
    text3->setPlainText(QString("额外速度值: %1").arg(getEspeed()));
    text4->setPlainText(QString("额外攻击力: %1").arg(getEattack()));
    text5->setPlainText(QString("可复活次数: %1").arg(getRevive()));
    text6->setPlainText(QString("武器范围值: %1").arg(getWeaponRange()));
    text7->setPlainText(QString("武器生效时: %1").arg(getLastTime()));

}
