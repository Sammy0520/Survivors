// mainwindow.cpp
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "Map.h"
#include "MapItem.h"
#include "global.h"
#include "UpgradeDialog.h"
#include "pausedialog.h"
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QTextDocument>
#include <QGraphicsView>
#include <QKeyEvent>
#include <QTimer>
#include <QRandomGenerator>
#include <QGraphicsProxyWidget>
#include <QDialog>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QFile>
#include <QAudioOutput>
#include <QMediaPlayer>

#include <fstream>
#include <iostream>
int checkCount = 0;

MainWindow::MainWindow(QWidget *parent, int characterId)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , map(new Map(11, 8, 10))
    , scene(new QGraphicsScene(this))
{
    this->setFixedSize(1164, 610);
    ui->setupUi(this);
    this->setWindowTitle("类幸存者");
    //play();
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



    isUpgrade = false;

    // 创建地图项并添加到场景中
    MapItem* mapItem = new MapItem(map);
    scene->addItem(mapItem);

    //如果为存档
    if(characterId == 4){
        loadGame();
        switch (characterNum) {
        case 1:
            qDebug() << 1;
            character = new Character(QPixmap(":res/role1_1.png"), QPixmap(":res/role1_2.png"), map, 5, 3, 5 * 74, 3 * 76, 32, 32,
                                      speed, lives , attack, weaponRange+3, lastTime, 1, scene);
            break;
        case 2:
            qDebug() << 2;
            character = new Character(QPixmap(":res/role2_1.png"), QPixmap(":res/role2_2.png"), map, 5, 3, 5 * 74, 3 * 76, 32, 32,
                                      speed, lives , attack, weaponRange+3, lastTime, 1, scene);
            break;
        case 3:
            qDebug() << 3;
            character = new Character(QPixmap(":res/role3_1.png"), QPixmap(":res/role3_2.png"), map, 5, 3, 5 * 74, 3 * 76, 32, 32,
                                      speed, lives , attack, weaponRange+4, lastTime, 1, scene);
            break;
        default:
            break;
        }
        character->stars = stars, character->coin = coins;
    }else{
        // 根据角色ID创建不同的Character对象
        switch (characterId) {
        case 1:
            qDebug() << 4;
            character = new Character(QPixmap(":res/role1_1.png"), QPixmap(":res/role1_2.png"), map, 5, 3, 5 * 74, 3 * 76, 32, 32,
                                      1+getEspeed()*0.125, 5+getElives() , 1+getEattack(), 3+getWeaponRange(), 2+getLastTime(), 1, scene);
            lastTime = 2+getLastTime();
            characterNum = 1;
            break;
        case 2:
            qDebug() << 5;
            character = new Character(QPixmap(":res/role2_1.png"), QPixmap(":res/role2_2.png"), map, 5, 3, 5 * 74, 3 * 76, 32, 32,
                                      0.5+getEspeed()*0.125, 6+getElives(), 1+getEattack(), 3+getWeaponRange(), 2+getLastTime(), 1, scene);
            lastTime = 2+getLastTime();
            characterNum = 2;
            break;
        case 3:
            qDebug() << 6;
            character = new Character(QPixmap(":res/role3_1.png"), QPixmap(":res/role3_2.png"), map, 5, 3, 5 * 74, 3 * 76, 32, 32,
                                      0.125+getEspeed()*0.125, 8+getElives(), 2+getEattack(), 4+getWeaponRange(), 2+getLastTime(), 1, scene);
            lastTime = 2+getLastTime();
            characterNum = 3;
            break;
        default:
            break;
        }
        lives = character->live, speed = character->speed, attack = character->attack;
        stars = 0, coins = 0;
    }

    // 将Character添加到场景中
    scene->addItem(character);

    // 初始化敌方单位
    for (int i = 0; i < 4; ++i) { // 假设初始有5个敌方单位
        int x = QRandomGenerator::global()->bounded(map->getWidth());
        if(map->isObstacle(x, 0) || map->isObstacle(x, 7)){
            continue;
        }
        if(i == 0 || i == 1){
            Enemy* enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, x,  0, 32, 32, 0.5, 3, 1, scene, character,false, 2);
            scene->addItem(enemy);
            enemies.push_back(enemy);
        }else{
            Enemy* enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, x,  7, 32, 32, 0.5, 3, 1, scene, character,false, 2);
            scene->addItem(enemy);
            enemies.push_back(enemy);
        }
    }
    for (int i = 0; i < 4; ++i) { // 假设初始有5个敌方单位
        int y = QRandomGenerator::global()->bounded(map->getHeight());
        if(map->isObstacle(0, y) || map->isObstacle(10, y)){
            continue;
        }
        if(i == 0 || i == 1){
            Enemy* enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, 0,  y, 32, 32, 0.5, 3, 1, scene, character,false, 2);
            scene->addItem(enemy);
            enemies.push_back(enemy);
        }else{
            Enemy* enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, 10,  y, 32, 32, 0.5, 3, 1, scene, character,false, 2);
            scene->addItem(enemy);
            enemies.push_back(enemy);
        }
    }
    Enemy* enemy = new Enemy(QPixmap(":res/enemy_2.png"), map, 10,  5, 32, 32, 0.5, 1, 1, scene, character, true, 2);
    scene->addItem(enemy);
    enemies.push_back(enemy);



    addBackgroundImage();

    // 创建视图并设置场景
    QGraphicsView* view = new QGraphicsView(scene, this);
    view->setSceneRect(0, 0, 1164, 610);
    view->setFixedSize(1164, 610);
    view->show();


    // QObject::connect(character, &Character::game_over, this, &MainWindow::on_game_over);
    // 初始化定时器
    gameCheckTimer = new QTimer(this);
    gameCheckTimer->setInterval(1000); // 每秒检查一次
    connect(gameCheckTimer, &QTimer::timeout, this, &MainWindow::checkGameState);
    gameCheckTimer->start();
}

void MainWindow::addBackgroundImage() {
    // 清除之前的所有图片项（只清除 (815, 0) 之后的区域）
    QList<QGraphicsItem*> items = scene->items();
    for (QGraphicsItem* item : items) {
        if (item->x() >= 814) {
            scene->removeItem(item);
        }
    }
    scene->update();

    // 创建一个 QPixmap 对象，加载你想要显示的图片
    QPixmap backgroundPixmap(":/res/background.png");

    // 创建一个 QGraphicsPixmapItem 对象，用于显示图片
    QGraphicsPixmapItem* backgroundItem = new QGraphicsPixmapItem(backgroundPixmap);

    // 设置图片在场景中的位置
    backgroundItem->setPos(815, 0); // x 从 815 开始，y 从 0 开始

    // 将图片项添加到场景中
    scene->addItem(backgroundItem);
    scene->update();

    // 创建按钮并设置属性
    QPushButton *selectCharacterButton = new QPushButton();
    selectCharacterButton->setFixedSize(70, 70);
    QIcon selectIcon(":/res/pause.png");
    selectCharacterButton->setIcon(selectIcon);
    selectCharacterButton->setIconSize(QSize(70, 70));
    selectCharacterButton->setStyleSheet("QPushButton { border: none; background: transparent; color: white; font: 24px Arial; }"
                                         "QPushButton:hover { icon: url(:/res/pause_hover.png); }");
    QGraphicsProxyWidget* pro = scene->addWidget(selectCharacterButton);
    pro->setPos(1070, 0);
    scene->update();

    // 连接按钮的点击信号
    connect(selectCharacterButton, &QPushButton::clicked,
            this, &MainWindow::on_selectCharacterButton_clicked);

    QGraphicsTextItem* text1 = scene->addText("生命值", QFont("FangSong", 20, QFont::Bold));
    text1->setPos(820, 25);
    text1->setDefaultTextColor(Qt::black);
    for(int i=0; i<lives; i++){
        QPixmap item1(":/res/1.png");
        QGraphicsPixmapItem* backgroundItem1 = new QGraphicsPixmapItem(item1);
        backgroundItem1->setPos(850 + (i%6) * 50, i<6 ? 70 : 120);
        scene->addItem(backgroundItem1);
        scene->update();
    }

    QGraphicsTextItem* text2 = scene->addText("速度", QFont("FangSong", 20, QFont::Bold));
    text2->setPos(820, 175);
    text2->setDefaultTextColor(Qt::black);
    for(int i=0; i<speed * 8; i++){
        QPixmap item1(":/res/2.png");
        QGraphicsPixmapItem* backgroundItem1 = new QGraphicsPixmapItem(item1);
        backgroundItem1->setPos(850 + (i%6) * 50, i<6 ? 220 : 270);
        scene->addItem(backgroundItem1);
        scene->update();
    }

    QGraphicsTextItem* text3 = scene->addText("攻击力", QFont("FangSong", 20, QFont::Bold));
    text3->setPos(820, 325);
    text3->setDefaultTextColor(Qt::black);
    for(int i=0; i<attack; i++){
        QPixmap item1(":/res/3.png");
        QGraphicsPixmapItem* backgroundItem1 = new QGraphicsPixmapItem(item1);
        backgroundItem1->setPos(850 + (i%6) * 50, i<6 ? 370 : 420);
        scene->addItem(backgroundItem1);
        scene->update();
    }

    QPixmap star(":/res/Star.png");
    QGraphicsPixmapItem* starItem = new QGraphicsPixmapItem(star);
    starItem->setPos(815, 480);
    scene->addItem(starItem);
    scene->update();
    QGraphicsTextItem* text4 = scene->addText("当前经验结晶: 0", QFont("FangSong", 20, QFont::Bold));
    text4->setPlainText(QString("当前经验结晶: %1").arg(stars));
    text4->setPos(830, 475);
    text4->setDefaultTextColor(Qt::black);


    QPixmap coin(":/res/Coin.png");
    QGraphicsPixmapItem* coinItem = new QGraphicsPixmapItem(coin);
    coinItem->setPos(815, 560);
    scene->addItem(coinItem);
    scene->update();
    QGraphicsTextItem* text5 = scene->addText("本局累计金币: 0", QFont("FangSong", 20, QFont::Bold));
    text5->setPlainText(QString("本局累计金币: %1").arg(coins));
    text5->setPos(830, 555);
    text5->setDefaultTextColor(Qt::black);
}

void MainWindow::updateGameState() {
    for (Enemy* enemy : enemies) {
        enemy->move(character);
        enemy->attack(character);
    }
    scene->update();
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_W:
        character->move(0, -1);
        break;
    case Qt::Key_S:
        character->move(0, 1);
        break;
    case Qt::Key_A:
        character->move(-1, 0);
        character->pressA();  // 切换到图片2
        break;
    case Qt::Key_D:
        character->move(1, 0);
        character->pressD();  // 切换到图片2
        break;
    default:
        break;
    }
    scene->update(); // 更新场景
}


void MainWindow::checkGameState() {
    checkCount++;
    character->coin++;
    if(lives != character->live){
        QPixmap coin(":/res/-1.png");
        QGraphicsPixmapItem* coinItem = new QGraphicsPixmapItem(coin);
        coinItem->setPos(character->get_x()+30, character->get_y()-20);
        scene->addItem(coinItem);
        scene->update();
        QTimer::singleShot(500, this, [this, coinItem](){
            scene->removeItem(coinItem);
            scene->update();
        });
    }
    lives = character->live, speed = character->speed, attack = character->attack;
    stars = character->stars, coins = character->coin;
    upgrade();
    addBackgroundImage();
    scene->update();
    if (character->is_dead()) {
        if(getRevive() > 0){
            character->live = 5;
            lives = 5;
            setRevive(getRevive() - 1);
            saveGlobalValues();
        }else{
            gameOver();
        }


        // // 暂停所有动画或更新
        // qDebug() << character->live;
        // scene->clear(); // 清除场景中的所有项
        // scene->addText("游戏结束", QFont("Arial", 48)); // 显示“游戏结束”
        // scene->update();

        // // 关闭当前窗口并返回到 StartWindow
        // this->close();
        // StartWindow *startWindow = new StartWindow();
        // startWindow->show();
        // startWindowCreated = true;
    }else{
        if(checkCount == 3){
            generateDropItem();
            return;
        }
        if(checkCount < 5){
            return;
        }
        checkCount = 0;
        Enemy* enemy;
        int pos = QRandomGenerator::global()->bounded(4);
        if (pos == 0){
            int x = QRandomGenerator::global()->bounded(map->getWidth());
            if(map->isObstacle(x, 0)) return;
            int type = QRandomGenerator::global()->bounded(8);
            int moveWay = QRandomGenerator::global()->bounded(4);
            if(type == 3){
                if(moveWay == 3){
                    enemy = new Enemy(QPixmap(":res/enemy_2.png"), map, x,  0, 32, 32, 0.5, 3, 1, scene, character,true, 3);
                }else{
                    enemy = new Enemy(QPixmap(":res/enemy_2.png"), map, x,  0, 32, 32, 0.5, 3, 1, scene, character,true, 2);
                }
            }else{
                if(moveWay == 3){
                    enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, x,  0, 32, 32, 0.5, 3, 1, scene, character,false, 3);
                }else{
                    enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, x,  0, 32, 32, 0.5, 3, 1, scene, character,false, 2);
                }
            }
        }else if(pos == 1){
            int x = QRandomGenerator::global()->bounded(map->getWidth());
            if(map->isObstacle(x, 7)) return;
            int type = QRandomGenerator::global()->bounded(8);
            int moveWay = QRandomGenerator::global()->bounded(4);
            if(type == 7){
                if(moveWay == 3){
                    enemy = new Enemy(QPixmap(":res/enemy_2.png"), map, x,  7, 32, 32, 0.5, 3, 1, scene, character,true, 1);
                }else{
                    enemy = new Enemy(QPixmap(":res/enemy_2.png"), map, x,  7, 32, 32, 0.5, 3, 1, scene, character,true, 2);
                }
            }else{
                if(moveWay == 3){
                    enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, x,  7, 32, 32, 0.5, 3, 1, scene, character,false, 1);
                }else{
                    enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, x,  7, 32, 32, 0.5, 3, 1, scene, character,false, 2);
                }
            }
        }else if(pos == 2){
            int y = QRandomGenerator::global()->bounded(map->getHeight());
            if(map->isObstacle(0, y)) return;
            int type = QRandomGenerator::global()->bounded(8);
            int moveWay = QRandomGenerator::global()->bounded(4);
            if(type == 4){
                if(moveWay == 3){
                    enemy = new Enemy(QPixmap(":res/enemy_2.png"), map, 0,  y, 32, 32, 0.5, 3, 1, scene, character,true, 4);
                }else{
                    enemy = new Enemy(QPixmap(":res/enemy_2.png"), map, 0,  y, 32, 32, 0.5, 3, 1, scene, character,true, 2);
                }
            }else{
                if(moveWay == 3){
                    enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, 0,  y, 32, 32, 0.5, 3, 1, scene, character,false, 4);
                }else{
                    enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, 0,  y, 32, 32, 0.5, 3, 1, scene, character,false, 2);
                }
            }
        }else{
            int y = QRandomGenerator::global()->bounded(map->getHeight());
            if(map->isObstacle(10, y)) return;
            int type = QRandomGenerator::global()->bounded(8);
            int moveWay = QRandomGenerator::global()->bounded(4);
            if(type == 0){
                if(moveWay == 3){
                    enemy = new Enemy(QPixmap(":res/enemy_2.png"), map, 10,  y, 32, 32, 0.5, 3, 1, scene, character,true, 0);
                }else{
                    enemy = new Enemy(QPixmap(":res/enemy_2.png"), map, 10,  y, 32, 32, 0.5, 3, 1, scene, character,true, 2);
                }
            }else{
                if(moveWay == 3){
                    enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, 10,  y, 32, 32, 0.5, 3, 1, scene, character,false, 0);
                }else{
                    enemy = new Enemy(QPixmap(":res/enemy_1.png"), map, 10,  y, 32, 32, 0.5, 3, 1, scene, character,false, 2);
                }
            }
        }
        scene->addItem(enemy);
        enemies.push_back(enemy);

    }
}

void MainWindow::upgrade(){
    if (stars > 20){
        stars = 0;
        character->stars = 0;
        gameCheckTimer->stop();
        for (Enemy* enemy : enemies) {
            enemy->pause();
        }
        character->pause();

        // 弹出升级窗口
        UpgradeDialog *dialog = new UpgradeDialog(this);
        connect(dialog, &UpgradeDialog::upgradeSelected, this, &MainWindow::onUpgradeSelected);
        dialog->exec();
        addBackgroundImage();
        scene->update();
    }
}

void MainWindow::onUpgradeSelected(int option) {
    // 根据选择的选项进行升级
    switch (option) {
    case 1: // 提升生命值
        character->live++;
        break;
    case 2: // 提升速度
        character->speed += 0.125;
        break;
    case 3: // 提升攻击力
        character->attack++;
        break;
    case 4: //扩大武器范围
        character->weaponRange++;
        break;
    case 5: //增大武器时间
        character->lastTime++;
    }


    // 重新开始游戏
    gameCheckTimer->start();
    for (Enemy* enemy : enemies) {
        enemy->resume();
    }
    character->resume();
}

void MainWindow::generateDropItem() {
    // 生成掉落物
    QRandomGenerator *rg = QRandomGenerator::global();
    int dropType = rg->bounded(8); // 0, 1, 2，概率为 1/3
    int x = rg->bounded(map->getWidth());
    int y = rg->bounded(map->getHeight());

    QGraphicsPixmapItem *dropItem = nullptr;

    if(dropType == 0){
        // 金币
        dropItem = new QGraphicsPixmapItem(QPixmap(":res/Coin.png"));
        dropItem->setPos(x * map->getTileWidth(), y * map->getTileHeight());
        scene->addItem(dropItem);
        QTimer::singleShot(5000, [this, dropItem, x, y]() {
            // 检查 character 是否在掉落物附近
            if(character->weaponRange <= 3){
                if (qAbs(character->get_x() - x * map->getTileWidth()) <= 75 &&
                    qAbs(character->get_y() - y * map->getTileHeight()) <= 75) {
                    // 拾取掉落物
                    character->coin++;
                } else {
                    // 移除掉落物
                    scene->removeItem(dropItem);
                    delete dropItem; // 释放内存
                }
            }else{
                if (qAbs(character->get_x() - x * map->getTileWidth()) <= 112.5 &&
                    qAbs(character->get_y() - y * map->getTileHeight()) <= 112.5) {
                    // 拾取掉落物
                    character->coin++;
                } else {
                    // 移除掉落物
                    scene->removeItem(dropItem);
                    delete dropItem; // 释放内存
                }
            }
        });
    }
    if(dropType == 1){ // 星星
        dropItem = new QGraphicsPixmapItem(QPixmap(":res/Star.png"));
        dropItem->setPos(x * map->getTileWidth(), y * map->getTileHeight());
        scene->addItem(dropItem);
        QTimer::singleShot(5000, [this, dropItem, x, y]() {
            // 检查 character 是否在掉落物附近
            if (qAbs(character->get_x() - x * map->getTileWidth()) <= 50 &&
                qAbs(character->get_y() - y * map->getTileHeight()) <= 50) {
                // 拾取掉落物
                character->stars++;
            } else {
                // 移除掉落物
                scene->removeItem(dropItem);
                delete dropItem; // 释放内存
            }
        });
    }
    if(dropType == 2){ // 爱心
        dropItem = new QGraphicsPixmapItem(QPixmap(":res/Heart.png"));
        dropItem->setPos(x * map->getTileWidth(), y * map->getTileHeight());
        scene->addItem(dropItem);
        QTimer::singleShot(5000, [this, dropItem, x, y]() {
            // 检查 character 是否在掉落物附近
            if (qAbs(character->get_x() - x * map->getTileWidth()) <= 50 &&
                qAbs(character->get_y() - y * map->getTileHeight()) <= 50) {
                // 拾取掉落物
                character->live++;
            } else {
                // 移除掉落物
                scene->removeItem(dropItem);
                delete dropItem; // 释放内存
            }
        });
    }
}

void MainWindow::gameOver() {
    setGlobalCoins(getGlobalCoins() + character->coin);

    gameCheckTimer->stop();
    character->pause();
    for(Enemy* enemy:enemies){
        enemy->pause();
    }
    character->pause();

    // /*添加暂停提示*/
    QGraphicsTextItem* pauseText = scene->addText("游戏结束\n本轮累计金币：0", QFont("lisu", 36));
    pauseText->setPlainText(QString("游戏结束\n本轮累计金币: %1").arg(coins));
    pauseText->setPos(scene->width() / 2 - pauseText->boundingRect().width() / 2, scene->height() / 2 - pauseText->boundingRect().height() / 2);
    // 其他游戏结束处理...
    isValid = 0;
    saveGame();
    QTimer::singleShot(5000, this, [this](){
        this->close();
        SelectCharacterWindow* selectCharacterWindow = new SelectCharacterWindow;
        selectCharacterWindow->show();
    });
}

const std::string SAVE_FILE_PATH = "game_state.txt";
void MainWindow::saveGame() {
    std::ofstream outFile(SAVE_FILE_PATH);
    if (outFile.is_open()) {
        outFile << isValid << std::endl;
        outFile << characterNum << std::endl;
        outFile << lives << std::endl;
        outFile << speed << std::endl;
        outFile << attack << std::endl;
        outFile << stars << std::endl;
        outFile << coins << std::endl;
        outFile << lastTime << std::endl;
        outFile.close();
    } else {
        std::cerr << "无法打开存档文件！" << std::endl;
    }
}
void MainWindow::loadGame() {
    std::ifstream inFile(SAVE_FILE_PATH);
    if (inFile.is_open()) {
        inFile >> isValid;
        inFile >> characterNum;
        inFile >> lives;
        inFile >> speed;
        inFile >> attack;
        inFile >> stars;
        inFile >> coins;
        inFile >> lastTime;
        inFile.close();
    } else {
        return;
        //std::cerr << "无法打开存档文件，将使用默认值。" << std::endl;
    }
}

void MainWindow::on_selectCharacterButton_clicked() {
    gameCheckTimer->stop();
    for(Enemy* enemy:enemies){
        enemy->pause();
    }
    character->pause();

    PauseDialog *pauseDialog = new PauseDialog(this);
    connect(pauseDialog, &PauseDialog::resumeGame, this, [this](){
        // 恢复游戏
        gameCheckTimer->start();
        for (Enemy* enemy : enemies) {
            enemy->resume();
        }
        character->resume();
    });
    connect(pauseDialog, &PauseDialog::saveGameAndExit, this, [this](){
        // 保存游戏并退出
        isValid = 1;
        saveGame();
        this->close();
    });
    pauseDialog->exec();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete gameCheckTimer;
}
