#include "Enemy.h"
#include "Character.h"
#include "beam.h"
#include <QGraphicsPixmapItem>

Enemy::Enemy(const QPixmap &image, Map* map, float x, float y, int width, int height, float speed, int health, int attack_num, QGraphicsScene* scene, Character * character, bool isMelee, int moveWay)
    : image(image), map(map), x(x), y(y), width(width), height(height), speed(speed), health(health), attack_num(attack_num), scene(scene), character(character), isMelee(isMelee), moveWay(moveWay) {
    posx = x * 74;
    posy = y * 76;

    // 初始化定时器
    moveTimer.setInterval(500 / speed); // 假设每秒移动一次
    QObject::connect(&moveTimer, &QTimer::timeout, [=](){
        Enemy::move(character);
    });
    moveTimer.start();

    if(!isMelee){
        attackTimer.setInterval(500); // 假设每秒检查一次攻击
        QObject::connect(&attackTimer, &QTimer::timeout, [=](){
            Enemy::attack(character);
            Enemy::take_damage(character);
        });
        attackTimer.start();
    }else{
        attackTimer.setInterval(5000); // 假设每秒检查一次攻击
        QObject::connect(&attackTimer, &QTimer::timeout, [=](){
            Enemy::attack(character);
            Enemy::take_damage(character);
        });
        attackTimer.start();
    }

    if(isMelee){
        attackRange = 200;
    }else{
         attackRange = 30; // 默认攻击范围为1格
    }
    attackCooldown = 2000; // 默认攻击冷却时间为2秒
    attackTimerCount = 0;
}

QRectF Enemy::boundingRect() const {
    return QRectF(posx, posy, width, height);
}

void Enemy::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    painter->drawPixmap(posx, posy, image);
}

void Enemy::move(Character* character) {
    float dx, dy, distance;

    switch (moveWay){
    case 0:
        x -= speed;
        if(!map->isObstacle(this->x, this->y) && this->x >= 0 && ceil(this->x) < map->getWidth() && this->y >= 0 && ceil(this->y) < map->getHeight()){
            posx = x * map->getTileWidth();
            posy = y * map->getTileHeight();
            scene->update();
        }else{
            x += speed;
            moveWay = 4 - moveWay;
        }
        break;

    case 1:
        y -= speed;
        if(!map->isObstacle(this->x, this->y) && this->x >= 0 && ceil(this->x) < map->getWidth() && this->y >= 0 && ceil(this->y) < map->getHeight()){
            posx = x * map->getTileWidth();
            posy = y * map->getTileHeight();
            scene->update();
        }else{
            y += speed;
            moveWay = 4 - moveWay;
        }
        break;

    case 2:
        // 向玩家方向移动
        dx = character->get_x() - posx;
        dy = character->get_y() - posy;
        distance = qSqrt(dx * dx + dy * dy);
        if (distance > 0) {
            dx /= distance;
            dy /= distance;
            this->x += dx * speed;
            this->y += dy * speed;
            if (!map->isObstacle(this->x, this->y) && this->x >= 0 && ceil(this->x) < map->getWidth() && this->y >= 0 && ceil(this->y) < map->getHeight()) {
                posx = x * map->getTileWidth();
                posy = y * map->getTileHeight();
                scene->update();
            }else{
                y -= dy * speed;
                if (!map->isObstacle(this->x, this->y) && this->x >= 0 && ceil(this->x) < map->getWidth() && this->y >= 0 && ceil(this->y) < map->getHeight()) {
                    posx = x * map->getTileWidth();
                    posy = y * map->getTileHeight();
                    scene->update();
                }else{
                    y += dy *speed;
                    x -= dx *speed;
                    if (!map->isObstacle(this->x, this->y) && this->x >= 0 && ceil(this->x) < map->getWidth() && this->y >= 0 && ceil(this->y) < map->getHeight()) {
                        posx = x * map->getTileWidth();
                        posy = y * map->getTileHeight();
                        scene->update();
                    }else{
                        y -= dy *speed;
                        for(int i=-1; i<=1; i++){
                            for(int j=-1; j<=1; j++){
                                if(i!=0 || j!=0){
                                    x += i * dx *speed;
                                    y += j * dy *speed;
                                    if(!map->isObstacle(x, y) && x >=0 && ceil(x) < map->getWidth() && y >=0 && ceil(y) < map->getHeight()){
                                        posx = x * map->getTileWidth();
                                        posy = y * map->getTileHeight();
                                        scene->update();
                                    }else{
                                        x -= i *speed;
                                        y -= j *speed;
                                    }
                                }
                            }
                        }
                    }
                }
            }

        }
        break;

    case 3:
        y += speed;
        if(!map->isObstacle(this->x, this->y) && this->x >= 0 && ceil(this->x) < map->getWidth() && this->y >= 0 && ceil(this->y) < map->getHeight()){
            posx = x * map->getTileWidth();
            posy = y * map->getTileHeight();
            scene->update();
        }else{
            y -= speed;
            moveWay = 4 - moveWay;
        }
        break;

    case 4:
        x += speed;
        if(!map->isObstacle(this->x, this->y) && this->x >= 0 && ceil(this->x) < map->getWidth() && this->y >= 0 && ceil(this->y) < map->getHeight()){
            posx = x * map->getTileWidth();
            posy = y * map->getTileHeight();
            scene->update();
        }else{
            x -= speed;
            moveWay = 4 - moveWay;
        }
        break;

    }
}

void Enemy::attack(Character* target) {
    if(isMelee){
        if (qAbs(posx - target->get_x()) <= attackRange && qAbs(posy - target->get_y()) <= attackRange && this->health > 0) {
            // 创建光束
            Beam* beam = new Beam(posx, posy, target->get_x(), target->get_y());
            scene->addItem(beam);
            scene->update();

            // 创建一个定时器来延迟检查 target 是否仍在范围内并产生伤害
            QTimer* damageTimer = new QTimer();
            QObject::connect(damageTimer, &QTimer::timeout, [this, beam, target, damageTimer]() {
                if (qAbs(posx - target->get_x()) <= attackRange && qAbs(posy - target->get_y()) <= attackRange && this->health > 0) {
                    target->take_damage(attack_num);
                    scene->update();
                }
                scene->removeItem(beam);
                delete beam; // 释放 beam 对象的内存
                delete damageTimer; // 释放定时器对象的内存
            });
            damageTimer->start(500); // 设置定时器间隔为 500 毫秒（0.5 秒）

            // 创建一个定时器来延迟删除 damageTimer 和 beam
            QTimer* deleteTimer = new QTimer();
            QObject::connect(deleteTimer, &QTimer::timeout, [deleteTimer]() {
                delete deleteTimer; // 释放定时器对象的内存
            });
            deleteTimer->start(1000); // 设置定时器间隔为 1000 毫秒（1 秒），确保 damageTimer 和 beam 被删除
        }
    }
    if (qAbs(posx - target->get_x()) <= attackRange && qAbs(posy - target->get_y()) <= attackRange && this->health > 0) {
        target->take_damage(attack_num);
    }
}

void Enemy::take_damage(Character* target){
    double range;
    if(target->weaponRange <= 3){
        range = 75;
    }else{
        range = 112.5;
    }
    if (qAbs(posx - target->get_x()) <= range && qAbs(posy - target->get_y()) <= range){
        if(target->on_attack() && health > 0){
            health -= target->attack;
            if(health <= 0){
                target->stars += 5;

                int rg = QRandomGenerator::global()->bounded(8);
                if(rg == 0){
                    QGraphicsPixmapItem *coinItem = new QGraphicsPixmapItem(QPixmap(":res/Coin.png"));
                    coinItem->setPos(posx, posy);
                    scene->addItem(coinItem);

                    QTimer::singleShot(1000, [coinItem, this, target]() {
                        scene->removeItem(coinItem);
                        target->coin++;
                    });
                }
                if(rg == 2){
                    QGraphicsPixmapItem *starItem = new QGraphicsPixmapItem(QPixmap(":res/Star.png"));
                    starItem->setPos(posx, posy);
                    scene->addItem(starItem);

                    QTimer::singleShot(1000, [starItem, this, target]() {
                        scene->removeItem(starItem);
                        target->stars++;
                    });
                }
                if(rg == 6){
                    QGraphicsPixmapItem *heartItem = new QGraphicsPixmapItem(QPixmap(":res/Heart.png"));
                    heartItem->setPos(posx, posy);
                    scene->addItem(heartItem);

                    QTimer::singleShot(1000, [heartItem, this, target]() {
                        scene->removeItem(heartItem);
                        target->live++;
                    });
                }

                scene->removeItem(this);
                scene->update();
            }
        }
    }
}
