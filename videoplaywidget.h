#ifndef VIDEOGUI_H
#define VIDEOGUI_H
#include <QWidget>
#include <QMediaPlayer>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include "myvideowidget.h"

class VideoGui : public QWidget
{
    Q_OBJECT
public:
    explicit VideoGui(QWidget *parent = nullptr);
    ~VideoGui();
private:
    // 播放器核心
    QMediaPlayer *mPlayer;
    MyVideoWidget *videoWidget;
    // 控件
    QPushButton *btnOpenFile;
    QPushButton *btnPlay;
    QPushButton *btnPause;
    QPushButton *btnStop;
    QPushButton *btnSound;
    QSlider *sliderPosition;
    QSlider *sliderVolumn_3;
    QLabel *labCurMedia;
    QLabel *label_curPlayTime;
    QString mDuration;
    QString mPosition;
    QString filePath;
    bool m_isMute = false; // 记录静音状态，用于切换文字

    void initUI();

    QString timeFormat(qint64 ms);
private slots:
    void slot_stateChange(QMediaPlayer::State state);
    void slot_durationChange(qint64 duration);
    void slot_positionChange(qint64 position);
    void on_btnOpenFile_clicked();
    void on_btnPlay_clicked();
    void on_btnPause_clicked();
    void on_btnStop_clicked();
    void on_btnSound_clicked();
    void on_sliderPosition_sliderMoved(int position);
};
#endif // VIDEOGUI_H
