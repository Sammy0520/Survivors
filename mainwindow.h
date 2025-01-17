// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <Map.h>
#include <character.h>
#include <Enemy.h>
#include "SelectCharacter.h"
#include <QGraphicsScene>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr, int characterId = 1);
    void updateGameState();
    void addBackgroundImage();
    void upgrade();
    void generateDropItem();
    void gameOver();
    void saveGame();
    void loadGame();
    ~MainWindow();

protected:
    void keyPressEvent(QKeyEvent *event) override;


private:
    Ui::MainWindow *ui;
    Map *map; // Map类的实例
    Character *character;  // Character类的实例
    std::vector<Enemy *> enemies;
    QGraphicsScene *scene; // 场景
    QTimer *gameCheckTimer; // 新增定时器
    void checkGameState();  // 新增检查游戏状态的方法
    bool isUpgrade;

    int lives, attack;
    float speed;
    int lastTime;
    int stars, coins;
    SelectCharacterWindow *selectCharacterWindow;  // 新增成员变量

    int isValid;
    int characterNum;

private slots:
    void onUpgradeSelected(int option);
    void on_selectCharacterButton_clicked();  // 新增槽函数
};

#endif // MAINWINDOW_H
