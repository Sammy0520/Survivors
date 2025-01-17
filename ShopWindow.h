// ShopWindow.h
#ifndef SHOPWINDOW_H
#define SHOPWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

class ShopWindow : public QWidget {
    Q_OBJECT
public:
    explicit ShopWindow(QWidget *parent = nullptr);

signals:
    void updateGlobalInfo();  // 定义信号

public slots:
    void buyItem(int itemID);

private:
    int globalCoins;
};

#endif // SHOPWINDOW_H
