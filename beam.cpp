#include "beam.h"

Beam::Beam(float startX, float startY, float endX, float endY)
    : startX(startX), startY(startY), endX(endX), endY(endY){
    qDebug() << startX << startY << endX << endY;
}

QRectF Beam::boundingRect() const {
    return QRectF(startX, startY, qAbs(endX - startX), qAbs(endY - startY));
}

void Beam::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    painter->setPen(QPen(QColorConstants::Svg::lightblue, 2)); // 设置光束颜色和宽度
    painter->drawLine(QPointF(startX, startY), QPointF(endX, endY));
}
