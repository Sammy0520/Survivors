#include "global.h"  // 包含 global.h
#include <fstream>
#include <iostream>
#include <QMediaPlayer>
#include <QUrl>
#include <QDebug>
#include <QAudioOutput>

int globalCoins = 0;  //
int extra_lives = 0;
int extra_speed = 0;
int extra_attack = 0;
int revive_counts = 0;
int weaponRange = 0;
int global_lastTime = 0;
// QMediaPlayer* music = new QMediaPlayer(this);  // 定义全局变量
// QAudioOutput* audioOutput = new QAudioOutput(this);

// 定义存档文件路径
const std::string SAVE_FILE_PATH = "global_values.txt";

// 存档函数
void saveGlobalValues() {
    std::ofstream outFile(SAVE_FILE_PATH);
    if (outFile.is_open()) {
        outFile << globalCoins << std::endl;
        outFile << extra_lives << std::endl;
        outFile << extra_speed << std::endl;
        outFile << extra_attack << std::endl;
        outFile << revive_counts << std::endl;
        outFile << weaponRange << std::endl;
        outFile << global_lastTime << std::endl;
        outFile.close();
    } else {
        std::cerr << "无法打开存档文件！" << std::endl;
    }
}



int getGlobalCoins() {  // 定义获取全局金币的函数
    return globalCoins;
}
void setGlobalCoins(int coins) {  // 定义设置全局金币的函数
    globalCoins = coins;
    saveGlobalValues();
}

int getElives(){
    return extra_lives;
}
void setElives(int lives){
    extra_lives = lives;
    saveGlobalValues();
}

int getEspeed(){
    return extra_speed;
}
void setEspeed(int speed){
    extra_speed = speed;
    saveGlobalValues();
}

int getEattack(){
    return extra_attack;
}
void getEattack(int attack){
    extra_attack = attack;
    saveGlobalValues();
}

int getRevive(){
    return revive_counts;
}
void setRevive(int revive){
    revive_counts = revive;
    saveGlobalValues();
}

int getWeaponRange(){
    return weaponRange;
}
void setWeaponRange(){
    weaponRange++;
    saveGlobalValues();
}

int getLastTime(){
    return global_lastTime;
}
void setLastTime(int time){
    global_lastTime = time;
    saveGlobalValues();
}


void loadGlobalValues() {
    std::ifstream inFile(SAVE_FILE_PATH);
    if (inFile.is_open()) {
        inFile >> globalCoins;
        inFile >> extra_lives;
        inFile >> extra_speed;
        inFile >> extra_attack;
        inFile >> revive_counts;
        inFile >> weaponRange;
        inFile >> global_lastTime;
        inFile.close();
    } else {
        return;
        std::cerr << "无法打开存档文件，将使用默认值。" << std::endl;
    }
}

void play(){
    // music->setSource(QUrl(":/res/music.wav"));
    // //music->play();

    // if (music->isAvailable()) {
    //     //music->setVolume(50);  // 设置音量，范围 0-100
    //     music->setAudioOutput(audioOutput);  // 将 QMediaPlayer 与 QAudioOutput 关联
    //     audioOutput->setVolume(1);
    //     qDebug() << "ok";
    //     music->play();  // 开始播放音乐
    // } else {
    //     qDebug() << "QMediaPlayer is not available";
    // }
}
