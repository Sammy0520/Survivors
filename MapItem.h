// MapItem.h
#ifndef MAPITEM_H
#define MAPITEM_H

#include <QGraphicsItem>
#include <QPainter>
#include "Map.h"

class MapItem : public QGraphicsItem {
public:
    MapItem(Map* map, QGraphicsItem* parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

private:
    Map* map;
};

#endif // MAPITEM_H
