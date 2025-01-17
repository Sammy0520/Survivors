#include "character.h"

Character::Character(const QPixmap &image1, const QPixmap &image2, Map* map, float x, float y, float posx, float posy,
                     int width, int height, float speed, int live, int attack,int weaponRange,
                     int lastTime, int quitTime, QGraphicsScene* scene)
    :image1(image1), image2(image2),currentImage(image1), map(map), x(x), y(y), posx(5*74), posy(3*76), width(width), height(height)
    ,speed(speed), live(live), attack(attack),weaponRange(weaponRange), lastTime(lastTime), quitTime(quitTime), scene(scene){

    if(weaponRange <= 3){
        weaponImage.load(":/res/role1.png");
    }else{
        weaponImage.load(":/res/role2.png");
    }

    stars = 0, coin = 0;
    // 设置定时器，初始间隔为 quitTime
    timer.setInterval(lastTime * 1000);
    QObject::connect(&timer, &QTimer::timeout,[=]() {
        showWeapon = !showWeapon;
        timer.setInterval(showWeapon ? lastTime*1000 : quitTime*1000);
        scene->update();
    });
    timer.start();
}

QRectF Character::boundingRect() const {
    return QRectF(posx, posy, width, height);
}

void Character::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    painter->drawPixmap(posx, posy, currentImage);
    if (showWeapon) {
        if(weaponRange <= 3){
            painter->drawPixmap(posx - 74, posy - 76, weaponImage);
        }else{
            weaponImage.load(":/res/role2.png");
            painter->drawPixmap(posx - 112.5, posy - 112.5, weaponImage);
        }
    }
}

void Character::move(int dx, int dy) {
    x += speed * dx;
    y += speed * dy;
    if (!map->isObstacle(x, y) && x >= 0 && ceil(x) < map->getWidth()  && y >= 0 && ceil(y) < map->getHeight()){
        posx = x * map->getTileWidth();
        posy = y * map->getTileHeight();
        if (scene) {
            scene->update(); // 更新整个场景
        }
    } else{
        x -= speed * dx;
        y -= speed * dy;
    }
    scene->update();
}



void Character::take_damage(int attack_num){
    if(live > 0){
        live -= attack_num;
    }
}

void Character::pressA() {
    currentImage = image2;
    if (scene) {
        scene->update(); // 更新整个场景
    }
}

void Character::pressD() {
    currentImage = image1;
    if (scene) {
        scene->update(); // 更新整个场景
    }
}
