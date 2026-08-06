#ifndef MUSICWIDGET_H
#define MUSICWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QListWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include <QFileInfo>
#include <QFileDialog>
#include <QTime>
#include <QPair>
#include <QTextCodec>
#include <algorithm>
#include "FuTcpServer.h"
#include "common.h"
#include "MusicSendThread.h"
#include <QStyledItemDelegate>

class LrcDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override
    {
        // 你的绘制代码，例如简单调用基类绘制：
        QStyledItemDelegate::paint(painter, option, index);
    }
};
class MusicWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MusicWidget(QWidget *parent = nullptr);
    ~MusicWidget();

    // 播放器相关
    QMediaPlayer *mPlayer = nullptr;
    QMediaPlaylist *mPlayList = nullptr;

    // 时间相关
    QString mDurationTime = "00:00";
    QString mPositionTime = "00:00";
    bool isPlay = false;

    // UI组件
    QListWidget *songListWidget;
    QListWidget *lyricsList;
    QLabel *timeLabel;
    QSlider *timeSlider;
    QSlider *soundSlider;
    QPushButton *playButton;

    // 网络相关
    FuTcpServer *fuTcpServer;
    MusicSendThread *musicSendthread = nullptr;

    // 歌词相关
    QList<QPair<int, QString>> currentLrics;
    int lastHighlightIndex = -1;

    // 函数
    QList<QPair<int, QString>> parseLrcFile(const QString &lrcFilePath);
    void loadMusicLrc(int index);
    void updateLrcOfposition(qint64 position);
    void initMusicWidget();

    // 回复函数（预留）
    void playMusiccAfter();
    void prevMusicAfter();
    void nextMusicAfter();

private:
    void sendCommand(int cmd);
    LrcDelegate *lrcDelegate = nullptr;
    qint64 m_totalDuration = 0;   // 歌曲总时长（毫秒）
    float m_currentProgress = 0.0f;   // 当前行进度
    int m_lastIndex = -1;             // 上一帧高亮行索引
public slots:
    void slot_playlistChanged(int rowNo);
    void slot_durationChanged(qint64 duration);
    void slot_positionChanged(qint64 position);
    void slot_addMusic();
    void slot_removeMusic();
    void slot_playMusic();
    void slot_prevMusic();
    void slot_nextMusic();
    void slot_changeSound(int value);
    void slot_stateChanged(QMediaPlayer::State state);
    void slot_doubleClicked(const QModelIndex &index);
};

#endif // MUSICWIDGET_H
