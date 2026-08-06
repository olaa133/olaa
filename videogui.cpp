#include "videogui.h"


VideoGui::VideoGui(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::VideoGui)
{
    ui->setupUi(this);
    this->mPlayer = new QMediaPlayer(this);
    this->mPlayer->setVideoOutput(ui->videoWidget);
    this->mPlayer->setVolume(10);
    ui->sliderVolumn_3->setValue(this->mPlayer->volume());

    this->connect(mPlayer,SIGNAL(stateChanged(QMediaPlayer::State)),this,SLOT(slot_stateChange()));
    this->connect(mPlayer,SIGNAL(durationChanged(qint64)),this,SLOT(slot_durationChange(qint64)));
    this->connect(mPlayer,SIGNAL(positionChanged(qint64)),this,SLOT(slot_positionChange(qint64)));

}

VideoGui::~VideoGui()
{
    delete ui;
}
void VideoGui::slot_stateChange(QMediaPlayer::State state)
{
    bool isPlaying = (state == QMediaPlayer::PlayingState);
    bool isPaused  = (state == QMediaPlayer::PausedState);
    bool isStopped = (state == QMediaPlayer::StoppedState);

    ui->btnPlay->setEnabled(isPaused || isStopped);   // 暂停或停止时可播放
    ui->btnPause->setEnabled(isPlaying);              // 播放时可暂停
    ui->btnStop->setEnabled(isPlaying || isPaused);   // 播放或暂停时可停止
}
void VideoGui::slot_durationChange(qint64 duration){
    ui->sliderPosition->setMaximum(duration);
        int secs = duration/1000;
        int mins = secs/60;
        secs = secs%60;
        mDuration = QString::number(mins)+":"+QString::number(secs);
        ui->label_curPlayTime->setText(mPosition+"/"+mDuration);
}
void VideoGui::slot_positionChange(qint64 position){
     ui->sliderPosition->blockSignals(true);
     ui->sliderPosition->setSliderPosition(position);
     ui->sliderPosition->blockSignals(false);
       int secs = position/1000;
       int mins = secs/60;
       secs = secs%60;
       mPosition = QString::number(mins)+":"+QString::number(secs);
       ui->label_curPlayTime->setText(mPosition+"/"+mDuration);
}


void VideoGui::on_btnOpenFile_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "选择视频文件", "../",
                                                "MP4(*.MP4);;all(*.*)");
    if (path.isEmpty())
        return;
    filePath = path;  // 更新成员变量
    mPlayer->setMedia(QUrl::fromLocalFile(filePath));
    mPlayer->play();
    QFileInfo fileInfo(filePath);
    ui->labCurMedia->setText(fileInfo.fileName());
    // 状态由 slot_stateChange 自动管理，无需手动设置按钮
}

void VideoGui::on_btnPlay_clicked()
{
 mPlayer->play();
}

void VideoGui::on_btnPause_clicked()
{
 mPlayer->pause();
}

void VideoGui::on_btnStop_clicked()
{
 mPlayer->stop();
}

void VideoGui::on_btnSound_clicked()
{
    bool muted = mPlayer->isMuted();
       mPlayer->setMuted(!muted);
}

void VideoGui::on_sliderPosition_sliderMoved(int position)
{
mPlayer->setPosition(position);
}
