// Map.h
#ifndef MAP_H
#define MAP_H

#include <QVector>
#include <QPair>
#include <QPixmap>
#include <QRandomGenerator>

class Map {
public:
    Map(int width, int height, int obstacleCount);
    void generateObstacles(int n);
    bool isObstacle(float x, float y) const;
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getTileWidth() const { return pic_width; }
    int getTileHeight() const { return pic_height; }
    QPixmap emptyTile1;
    QPixmap emptyTile2;
    QPixmap obstacleTile;

private:
    int width;
    int height;
    QVector<QPair<int, int>> obstacles;
    int pic_width;
    int pic_height;
    QRandomGenerator* randomGenerator;
};

#endif // MAP_H
