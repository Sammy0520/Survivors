#ifndef BEAM_H
#define BEAM_H

#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QPainter>
#include <QRectF>

class Beam : public QGraphicsItem {
public:
    Beam(float startX, float startY, float endX, float endY);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    float startX, startY, endX, endY;
};

#endif // BEAM_H
