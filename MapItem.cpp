// MapItem.cpp
#include "MapItem.h"

MapItem::MapItem(Map* map, QGraphicsItem* parent)
    : QGraphicsItem(parent), map(map) {
}

QRectF MapItem::boundingRect() const {
    return QRectF(0, 0, map->getWidth() * map->getTileWidth(), map->getHeight() * map->getTileHeight());
}

void MapItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    for (int x = 0; x < map->getWidth(); ++x) {
        for (int y = 0; y < map->getHeight(); ++y) {
            if (map->isObstacle(x, y)) {
                painter->drawPixmap(x * map->getTileWidth(), y * map->getTileHeight(), map->obstacleTile);
            } else {
                if ((x + y) % 3 == 0 || (x - y) % 4 == 1) {
                    painter->drawPixmap(x * map->getTileWidth(), y * map->getTileHeight(), map->emptyTile2);
                } else {
                    painter->drawPixmap(x * map->getTileWidth(), y * map->getTileHeight(), map->emptyTile1);
                }
            }
        }
    }
}
