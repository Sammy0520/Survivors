#ifndef SELECTCHARACTER_H
#define SELECTCHARACTER_H


#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QGraphicsTextItem>

class SelectCharacterWindow : public QWidget {
    Q_OBJECT

public:
    SelectCharacterWindow(QWidget *parent = nullptr);

    void paintEvent(QPaintEvent *event);

public slots:
    void updateGlobalInfo(QGraphicsTextItem* text1, QGraphicsTextItem* text2,
                          QGraphicsTextItem* text3, QGraphicsTextItem* text4,
                          QGraphicsTextItem* text5, QGraphicsTextItem* text6,
                          QGraphicsTextItem* text7);

signals:
    void characterSelected(int characterId);
};

#endif // SELECTCHARACTER_H
