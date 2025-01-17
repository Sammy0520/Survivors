#ifndef PAUSEDIALOG_H
#define PAUSEDIALOG_H

#include <QDialog>
#include <QPushButton>

class PauseDialog : public QDialog {
    Q_OBJECT

public:
    explicit PauseDialog(QWidget *parent = nullptr);

signals:
    void resumeGame();
    void saveGameAndExit();

private slots:
    void on_resumeButton_clicked();
    void on_saveButton_clicked();

private:
    QPushButton *resumeButton; //返回游戏
    QPushButton *saveButton; //存档退出
};

#endif // PAUSEDIALOG_H
