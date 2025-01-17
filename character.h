#ifndef CHARACTER_H
#define CHARACTER_H

#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QPixmap>
#include <QPainter>
#include <Map.h>
#include <QTimer>
#include <QObject>

class Character :public QGraphicsItem{
public:
    Character(const QPixmap &image1, const QPixmap &image2, Map* map, float x, float y, float posx, float posy,
              int width, int height, float speed, int live, int attack, int weaponRange,
              int lastTime, int quitTime, QGraphicsScene* scene);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget);
    void move(int dx, int dy);
    void pressA();  // 按下A键时调用
    void pressD();  // 按下D键时调用
    float get_x(){return posx;}
    float get_y(){return posy;}
    void take_damage(int attack_num);
    bool is_dead(){return live<=0;}
    bool on_attack(){return showWeapon;}
    void pause(){
        timer.stop();
    }
    void resume(){
        timer.start();
    }


public:
    int live, attack;
    float speed;
    int coin, stars;
    int weaponRange;
    int lastTime, quitTime;

private:
    QPixmap image1, image2;
    QPixmap currentImage;
    Map* map;
    float x;
    float y;
    float posx, posy;
    int width, height;

    QPixmap weaponImage;
    QTimer timer; // 定时器
    bool showWeapon = true; // 控制武器效果图片是否显示的布尔值
    QGraphicsScene* scene;  // 添加一个指向场景的指针
};

#endif // CHARACTER_H
