#ifndef ENEMY_H
#define ENEMY_H

#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QPixmap>
#include <QPainter>
#include <QTimer>
#include <QRandomGenerator>
#include <QVector>
#include "Map.h"
#include "character.h"

class Enemy : public QGraphicsItem {

public:
    Enemy(const QPixmap &image, Map* map, float x, float y, int width, int height, float speed, int health, int attack_num, QGraphicsScene* scene, Character* character, bool isMelee, int moveWay);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void move(Character* character);
    void attack(Character* target);
    void take_damage(Character* target);
    int get_moveWay(){return moveWay;}
    void pause(){
        moveTimer.stop();
        attackTimer.stop();
    }
    void resume(){
        moveTimer.start();
        attackTimer.start();
    }

protected:
    QPixmap image;
    Map* map;
    float x, y;
    float posx, posy;
    int width, height;
    float speed;
    int health, attack_num;
    QTimer moveTimer;
    QTimer attackTimer;
    QGraphicsScene* scene;
    bool isMelee; // 是否为近战单位
    int moveWay; //移动方式 0向左， 1向上，2向目标，3向下，4向右
    int attackRange; // 攻击范围
    int attackCooldown; // 攻击冷却时间
    int attackTimerCount; // 攻击计时器
    Character* character;

    void updatePosition();
    void checkCollision();
};

#endif // ENEMY_H
