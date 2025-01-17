#include "PauseDialog.h"

PauseDialog::PauseDialog(QWidget *parent) : QDialog(parent) {
    this->setFixedSize(300, 150);
    this->setWindowTitle("游戏暂停");

    resumeButton = new QPushButton("返回游戏", this);
    resumeButton->setFixedSize(200, 50);
    resumeButton->move(50, 30);

    saveButton = new QPushButton("存档", this);
    saveButton->setFixedSize(200, 50);
    saveButton->move(50, 90);
    
    connect(resumeButton, &QPushButton::clicked, this, &PauseDialog::on_resumeButton_clicked);
    connect(saveButton, &QPushButton::clicked, this, &PauseDialog::on_saveButton_clicked);
}

void PauseDialog::on_resumeButton_clicked() {
    emit resumeGame();
    this->close();
}

void PauseDialog::on_saveButton_clicked() {
    emit saveGameAndExit();
    this->close();
}
