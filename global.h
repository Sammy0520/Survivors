// global.h
#ifndef GLOBAL_H
#define GLOBAL_H
#include <QMediaPlayer>

extern int globalCoins;  // 声明全局变量
extern int extra_lives;
extern int extra_speed;
extern int extra_attack;
extern int revive_counts;
extern int weaponRange;
extern int global_lastTime;
//extern QMediaPlayer *music;

int getGlobalCoins();  // 声明获取全局金币的函数
void setGlobalCoins(int coins);  // 声明设置全局金币的函数

int getElives();
void setElives(int lives);

int getEspeed();
void setEspeed(int speed);

int getEattack();
void getEattack(int attack);

int getRevive();
void setRevive(int revive);

int getWeaponRange();
void setWeaponRange();

int getLastTime();
void setLastTime(int time);

// 声明存档和读档函数
void saveGlobalValues();
void loadGlobalValues();

void play();



#endif // GLOBAL_H
