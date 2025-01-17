// UpgradeDialog.cpp
#include "UpgradeDialog.h"
#include <QRandomGenerator>
#include <QSet>

UpgradeDialog::UpgradeDialog(QWidget *parent) : QDialog(parent) {
    this->setFixedSize(200, 150);
    this->setWindowTitle("局内强化");
    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *label = new QLabel("选择升级内容:", this);
    layout->addWidget(label);

    QPushButton *button1 = new QPushButton("提升生命值", this);
    QPushButton *button2 = new QPushButton("提升速度", this);
    QPushButton *button3 = new QPushButton("提升攻击力", this);
    QPushButton *button4 = new QPushButton("扩大武器范围", this);
    QPushButton *button5 = new QPushButton("增加武器时间", this);

    // 将所有按钮初始设置为隐藏
    button1->hide();
    button2->hide();
    button3->hide();
    button4->hide();
    button5->hide();

    QSet<int> numbers;
    QRandomGenerator *rg = QRandomGenerator::global();

    while (numbers.size() < 3) {
        int number = rg->bounded(1, 5 + 1); // 生成1到range的随机数
        numbers.insert(number);
    }

    for(int num: numbers){
        switch (num) {
        case 1:
            layout->addWidget(button1);
            button1->show();
            break;
        case 2:
            layout->addWidget(button2);
            button2->show();
            break;
        case 3:
            layout->addWidget(button3);
            button3->show();
            break;
        case 4:
            layout->addWidget(button4);
            button4->show();
            break;
        case 5:
            layout->addWidget(button5);
            button5->show();
            break;
        default:
            break;
        }
    }

    // layout->addWidget(button1);
    // layout->addWidget(button2);
    // layout->addWidget(button3);

    connect(button1, &QPushButton::clicked, this, [this]() { emit upgradeSelected(1); accept(); });
    connect(button2, &QPushButton::clicked, this, [this]() { emit upgradeSelected(2); accept(); });
    connect(button3, &QPushButton::clicked, this, [this]() { emit upgradeSelected(3); accept(); });
    connect(button4, &QPushButton::clicked, this, [this]() { emit upgradeSelected(4); accept(); });
    connect(button5, &QPushButton::clicked, this, [this]() { emit upgradeSelected(5); accept(); });





    setLayout(layout);
    setWindowTitle("升级选择");
}
