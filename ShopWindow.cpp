// ShopWindow.cpp
#include "ShopWindow.h"
#include "global.h"

ShopWindow::ShopWindow(QWidget *parent) : QWidget(parent) {
    this->setFixedSize(400, 200);
    this->setWindowTitle("商店");
    globalCoins = getGlobalCoins();

    QLabel *coinLabel = new QLabel("金币: " + QString::number(globalCoins), this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(coinLabel);

    QPushButton *buyItem1 = new QPushButton("生命值+1 (200金币)", this);
    QPushButton *buyItem2 = new QPushButton("速度+1 (100金币)", this);
    QPushButton *buyItem3 = new QPushButton("攻击力+1 (100金币)", this);
    QPushButton *buyItem4 = new QPushButton("复活次数+1 (500金币)", this);
    QPushButton *buyItem5 = new QPushButton("最大化武器范围 (100金币)", this);
    QPushButton *buyItem6 = new QPushButton("武器时间+1 (100金币)", this);
    layout->addWidget(buyItem1);
    layout->addWidget(buyItem2);
    layout->addWidget(buyItem3);
    layout->addWidget(buyItem4);
    layout->addWidget(buyItem5);
    layout->addWidget(buyItem6);

    connect(buyItem1, &QPushButton::clicked, this, [this](){ buyItem(1); });
    connect(buyItem2, &QPushButton::clicked, this, [this](){ buyItem(2); });
    connect(buyItem3, &QPushButton::clicked, this, [this](){ buyItem(3); });
    connect(buyItem4, &QPushButton::clicked, this, [this](){ buyItem(4); });
    connect(buyItem5, &QPushButton::clicked, this, [this](){ buyItem(5); });
    connect(buyItem6, &QPushButton::clicked, this, [this](){ buyItem(6); });

    setLayout(layout);
}

void ShopWindow::buyItem(int itemID) {
    int price = 0;
    switch (itemID) {
    case 1:
        price = 200;
        if(globalCoins >= price){
            setGlobalCoins(globalCoins - price);
            setElives(getElives() + 1);
        }
        break;
    case 2:
        price = 100;
        if(globalCoins >= price){
            setGlobalCoins(globalCoins - price);
            setEspeed(getEspeed() + 1);
        }
        break;
    case 3:
        price = 100;
        if(globalCoins >= price){
            setGlobalCoins(globalCoins - price);
            getEattack(getEattack() + 1);
        }
        break;
    case 4:
        price = 500;
        if(globalCoins >= price){
            setGlobalCoins(globalCoins - price);
            setRevive(getRevive() + 1);
        }
        break;
    case 5:
        price = 100;
        if(globalCoins >= price){
            setGlobalCoins(globalCoins - price);
            setWeaponRange();
        }
        break;
    case 6:
        price = 100;
        if(globalCoins >= price){
            setGlobalCoins(globalCoins - price);
            setLastTime(getLastTime() + 1);
        }
        break;
        // 添加更多道具...
    }
    updateGlobalInfo();
    this->close();
}
