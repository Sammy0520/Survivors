// Map.cpp
#include "Map.h"
#include <QDateTime>

Map::Map(int width, int height, int obstacleCount)
    : width(width), height(height), randomGenerator(new QRandomGenerator(QDateTime::currentMSecsSinceEpoch())) {
    generateObstacles(obstacleCount);
    emptyTile1.load(":/res/map1.jpg");
    emptyTile2.load(":/res/map2.jpg");
    obstacleTile.load(":/res/map3.jpg");
    pic_width = emptyTile1.width();
    pic_height = emptyTile1.height();
}

void Map::generateObstacles(int n) {
    for (int i = 0; i < n; ++i) {
        int x = randomGenerator->bounded(width);
        int y = randomGenerator->bounded(height);
        if(x != 5 || y != 3){
            obstacles.append(qMakePair(x, y));
        }
    }
}

bool Map::isObstacle(float x, float y) const {
    int ix = static_cast<int>(floor(x));
    int iy = static_cast<int>(floor(y));
    int cx = static_cast<int>(ceil(x));
    int cy = static_cast<int>(ceil(y));

    if (floor(x) == x && floor(y) == y) {
        return obstacles.contains(qMakePair(ix, iy));
    } else if (floor(x) == x) {
        return obstacles.contains(qMakePair(ix, iy)) || obstacles.contains(qMakePair(ix, cy));
    } else if (floor(y) == y) {
        return obstacles.contains(qMakePair(ix, iy)) || obstacles.contains(qMakePair(cx, iy));
    }
    return obstacles.contains(qMakePair(ix, iy)) || obstacles.contains(qMakePair(cx, iy)) ||
           obstacles.contains(qMakePair(ix, cy)) || obstacles.contains(qMakePair(cx, cy));
}
