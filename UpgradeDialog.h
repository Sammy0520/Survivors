// UpgradeDialog.h
#ifndef UPGRADEDIALOG_H
#define UPGRADEDIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

class UpgradeDialog : public QDialog {
    Q_OBJECT
public:
    UpgradeDialog(QWidget *parent = nullptr);

signals:
    void upgradeSelected(int option);
};

#endif // UPGRADEDIALOG_H
