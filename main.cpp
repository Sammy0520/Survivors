#include "startWindow.h"
#include "selectCharacter.h"
// #include "global.h"

#include <QApplication>
#include <QMediaPlayer>
#include <QAudioOutput>


int main(int argc, char *argv[]){

    QApplication app(argc, argv);

    QMediaPlayer* music = new QMediaPlayer();  // 定义全局变量
    QAudioOutput* audioOutput = new QAudioOutput();
    music->setSource(QUrl("qrc:/res/music.wav"));
    //music->play();

    if (music->isAvailable()) {
        //music->setVolume(50);  // 设置音量，范围 0-100
        music->setAudioOutput(audioOutput);  // 将 QMediaPlayer 与 QAudioOutput 关联
        audioOutput->setVolume(0.5);
        music->play();  // 开始播放

        // 连接 mediaStatusChanged 信号来实现循环播放
        QObject::connect(music, &QMediaPlayer::mediaStatusChanged, [&music](QMediaPlayer::MediaStatus status){
            if (status == QMediaPlayer::EndOfMedia) {
                // 当播放到媒体末尾时，重置播放位置到开头并重新开始播放
                music->setPosition(0);
                music->play();
            }
        });
    } else {
        qDebug() << "QMediaPlayer is not available";
    }

    StartWindow startWindow;
    SelectCharacterWindow *selectCharacterWindow = nullptr;
    //MainWindow *mainWindow = nullptr;

    QObject::connect(&startWindow, &StartWindow::startGame, [&](){
        startWindow.close();
        selectCharacterWindow = new SelectCharacterWindow();
        selectCharacterWindow->show();
        // QObject::connect(selectCharacterWindow, &SelectCharacterWindow::characterSelected, [&](int characterId){
        //     selectCharacterWindow->close();
        //     mainWindow = new MainWindow(nullptr, characterId);
        //     mainWindow->show();
        // });
    });

    startWindow.show();
    return app.exec();
}
