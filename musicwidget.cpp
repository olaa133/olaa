#include "MusicWidget.h"
#include <QTextStream>
#include <QDebug>
#include <QRegularExpression>
#include <QAbstractSocket>
#include <QIcon>
#include <QFile>
#include <QFileInfo>
#include <QFileDialog>
#include <QTime>
#include <QTextCodec>
#include <algorithm>
#include <QLinearGradient>

MusicWidget::MusicWidget(QWidget *parent)

    : QWidget(parent), lastHighlightIndex(-1), isPlay(false)
{
    initMusicWidget();
}

MusicWidget::~MusicWidget()
{
    if (musicSendthread != nullptr) {
        musicSendthread->setStop(true);
        if (!musicSendthread->wait(3000)) {
            qWarning() << "MusicSendThread timed out, terminating.";
            musicSendthread->terminate();
            musicSendthread->wait();
        }
        delete musicSendthread;
        musicSendthread = nullptr;
    }
}

void MusicWidget::sendCommand(int cmd)
{
    if (fuTcpServer && fuTcpServer->socket &&
        fuTcpServer->socket->state() == QAbstractSocket::ConnectedState) {
        fuTcpServer->command = cmd;
        fuTcpServer->socket->write(QString::number(cmd).toUtf8());
    }
}

void MusicWidget::initMusicWidget()
{
    // 整体主布局
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(15, 10, 15, 10);
    mainLayout->setSpacing(15);

    // ========== 左侧：播放列表 ==========
    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->setSpacing(8);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    connect(mPlayer, &QMediaPlayer::durationChanged, this, [this](qint64 duration) {
        m_totalDuration = duration;
    });

    QLabel *listTitle = new QLabel(" 播放列表", this);
    listTitle->setStyleSheet(
        "font-weight: bold; font-size: 15px; padding: 6px 0px; "
        "border-bottom: 2px solid #2196F3; color: #333;"
    );
    leftLayout->addWidget(listTitle);

    songListWidget = new QListWidget(this);
    songListWidget->setMinimumWidth(220);
    songListWidget->setStyleSheet(
        "QListWidget { border: 1px solid #ccc; border-radius: 6px; background: white; }"
        "QListWidget::item { padding: 6px 10px; border-bottom: 1px solid #eee; }"
        "QListWidget::item:hover { background: #e3f2fd; }"
        "QListWidget::item:selected { background: #bbdefb; color: black; }"
    );
    leftLayout->addWidget(songListWidget, 1);

    // 管理按钮
    QHBoxLayout *manageLayout = new QHBoxLayout();
    manageLayout->setSpacing(8);
    manageLayout->setContentsMargins(0, 0, 0, 0);

    QPushButton *addButton = new QPushButton(this);
    addButton->setIcon(QIcon(":/images/plus.png"));
    addButton->setIconSize(QSize(28, 28));
    addButton->setFixedSize(36, 36);
    addButton->setToolTip("添加音乐");
    addButton->setStyleSheet(
        "QPushButton { background: transparent; border: 1px solid #ddd; border-radius: 18px; }"
        "QPushButton:hover { background: #e3f2fd; border-color: #2196F3; }"
    );
    connect(addButton, &QPushButton::clicked, this, &MusicWidget::slot_addMusic);

    QPushButton *removeButton = new QPushButton(this);
    removeButton->setIcon(QIcon(":/images/minus.png"));
    removeButton->setIconSize(QSize(28, 28));
    removeButton->setFixedSize(36, 36);
    removeButton->setToolTip("删除选中歌曲");
    removeButton->setStyleSheet(
        "QPushButton { background: transparent; border: 1px solid #ddd; border-radius: 18px; }"
        "QPushButton:hover { background: #ffebee; border-color: #f44336; }"
    );
    connect(removeButton, &QPushButton::clicked, this, &MusicWidget::slot_removeMusic);

    manageLayout->addWidget(addButton);
    manageLayout->addWidget(removeButton);
    manageLayout->addStretch();
    leftLayout->addLayout(manageLayout);

    // ========== 右侧：歌词 + 控制 ==========
    QVBoxLayout *rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(10);
    rightLayout->setContentsMargins(0, 0, 0, 0);

    QLabel *lrcTitle = new QLabel(" 歌词", this);
    lrcTitle->setStyleSheet(
        "font-weight: bold; font-size: 15px; padding: 6px 0px; "
        "border-bottom: 2px solid #2196F3; color: #333;"
    );
    rightLayout->addWidget(lrcTitle);

    lyricsList = new QListWidget(this);
    lyricsList->setMinimumHeight(160);
    lyricsList->setStyleSheet(
        "QListWidget { background-color: #fafafa; border: 1px solid #ddd; border-radius: 6px; }"
        "QListWidget::item { padding: 4px 15px; border-radius: 4px; margin: 2px 8px; }"
    );
    lyricsList->setSelectionMode(QAbstractItemView::NoSelection);
    lyricsList->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    rightLayout->addWidget(lyricsList, 1);

    // 控制按钮
    QHBoxLayout *controlLayout = new QHBoxLayout();
    controlLayout->setSpacing(12);
    controlLayout->setContentsMargins(0, 5, 0, 5);

    QPushButton *prevButton = new QPushButton(this);
    prevButton->setIcon(QIcon(":/images/bfzn_001.png"));
    prevButton->setIconSize(QSize(34, 34));
    prevButton->setFixedSize(46, 46);
    prevButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: #eeeeee; border-radius: 23px; }"
    );
    connect(prevButton, &QPushButton::clicked, this, &MusicWidget::slot_prevMusic);

    playButton = new QPushButton(this);
    playButton->setIcon(QIcon(":/images/bfzn_004.png"));   // 播放图标
    playButton->setIconSize(QSize(40, 40));
    playButton->setFixedSize(52, 52);
    playButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: #e0e0e0; border-radius: 26px; }"
    );
    connect(playButton, &QPushButton::clicked, this, &MusicWidget::slot_playMusic);

    QPushButton *nextButton = new QPushButton(this);
    nextButton->setIcon(QIcon(":/images/bfzn_002.png"));
    nextButton->setIconSize(QSize(34, 34));
    nextButton->setFixedSize(46, 46);
    nextButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: #eeeeee; border-radius: 23px; }"
    );
    connect(nextButton, &QPushButton::clicked, this, &MusicWidget::slot_nextMusic);

    controlLayout->addStretch();
    controlLayout->addWidget(prevButton);
    controlLayout->addWidget(playButton);
    controlLayout->addWidget(nextButton);
    controlLayout->addStretch();
    rightLayout->addLayout(controlLayout);

    // 进度条
    QHBoxLayout *progressLayout = new QHBoxLayout();
    progressLayout->setSpacing(6);

    timeSlider = new QSlider(Qt::Horizontal, this);
    timeSlider->setRange(0, 0);
    timeSlider->setStyleSheet(
        "QSlider::groove:horizontal { height: 6px; background: #ccc; border-radius: 3px; }"
        "QSlider::sub-page:horizontal { background: #2196F3; border-radius: 3px; }"
        "QSlider::handle:horizontal { background: #1976D2; width: 14px; margin: -4px 0; border-radius: 7px; }"
    );

    timeLabel = new QLabel("00:00 / 00:00", this);
    timeLabel->setAlignment(Qt::AlignCenter);
    timeLabel->setStyleSheet("font-size: 11px; color: #666;");

    progressLayout->addWidget(timeSlider, 1);
    progressLayout->addWidget(timeLabel);
    rightLayout->addLayout(progressLayout);

    // 音量控制
    QHBoxLayout *soundLayout = new QHBoxLayout();
    soundLayout->setSpacing(6);
    soundLayout->setContentsMargins(0, 0, 0, 0);

    QLabel *soundIconLabel = new QLabel("♪", this);
    soundIconLabel->setStyleSheet("font-size: 16px; color: #555;");
    soundIconLabel->setFixedWidth(20);

    soundSlider = new QSlider(Qt::Horizontal, this);
    soundSlider->setRange(0, 100);
    soundSlider->setValue(50);
    soundSlider->setFixedWidth(100);
    soundSlider->setStyleSheet(
        "QSlider::groove:horizontal { height: 4px; background: #ccc; border-radius: 2px; }"
        "QSlider::sub-page:horizontal { background: #2196F3; border-radius: 2px; }"
        "QSlider::handle:horizontal { background: #1976D2; width: 12px; margin: -4px 0; border-radius: 6px; }"
    );
    connect(soundSlider, &QSlider::valueChanged, this, &MusicWidget::slot_changeSound);

    soundLayout->addStretch();
    soundLayout->addWidget(soundIconLabel);
    soundLayout->addWidget(soundSlider);
    soundLayout->addStretch();
    rightLayout->addLayout(soundLayout);

    // ===== 组装 =====
    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 2);

    // ========== 播放器初始化 ==========
    mPlayer = new QMediaPlayer(this);
    mPlayList = new QMediaPlaylist(this);
    mPlayList->setPlaybackMode(QMediaPlaylist::Loop);
    mPlayer->setPlaylist(mPlayList);
    mPlayer->setVolume(50);

    // ========== 信号与槽连接 ==========
    connect(mPlayer, &QMediaPlayer::stateChanged,
            this, &MusicWidget::slot_stateChanged);
    connect(mPlayer, &QMediaPlayer::positionChanged,
            this, &MusicWidget::slot_positionChanged);
    connect(mPlayer, &QMediaPlayer::durationChanged,
            this, &MusicWidget::slot_durationChanged);
    connect(mPlayList, &QMediaPlaylist::currentIndexChanged,
            this, &MusicWidget::slot_playlistChanged);
    connect(songListWidget, &QListWidget::doubleClicked,
            this, &MusicWidget::slot_doubleClicked);

    fuTcpServer = FuTcpServer::getTcpServer();

    // 初始歌词提示
    lyricsList->addItem("（请添加音乐文件）");
    lyricsList->item(0)->setTextAlignment(Qt::AlignCenter);
    lyricsList->item(0)->setForeground(Qt::gray);
    lrcDelegate = new LrcDelegate(this);
    lyricsList->setItemDelegate(lrcDelegate);
    lyricsList->setUniformItemSizes(true);
}

// ========== 播放状态改变 ==========
void MusicWidget::slot_stateChanged(QMediaPlayer::State state)
{
    if (mPlayList->isEmpty()) return;

    if (state == QMediaPlayer::PlayingState) {
        playButton->setIcon(QIcon(":/images/bfzn_003.png"));  // 暂停图标
        isPlay = true;
    } else {
        playButton->setIcon(QIcon(":/images/bfzn_004.png"));  // 播放图标
        isPlay = false;
    }
}

// ========== 播放/暂停 ==========
void MusicWidget::slot_playMusic()
{
    if (mPlayList->isEmpty()) return;

    if (isPlay) {
        mPlayer->pause();
        playButton->setIcon(QIcon(":/images/bfzn_004.png"));
        isPlay = false;
    } else {
        mPlayer->play();
        playButton->setIcon(QIcon(":/images/bfzn_003.png"));
        isPlay = true;
    }

    sendCommand(isPlay ? Common::playMusic : Common::pauseMusic);
}

// ========== 播放列表切换 ==========
void MusicWidget::slot_playlistChanged(int rowNo)
{
    if (rowNo < 0 || rowNo >= mPlayList->mediaCount()) return;

    songListWidget->setCurrentRow(rowNo);
    loadMusicLrc(rowNo);

    // 停止上一次发送线程
    if (musicSendthread != nullptr) {
        musicSendthread->setStop(true);
        if (!musicSendthread->wait(2000)) {
            musicSendthread->terminate();
            musicSendthread->wait();
        }
        delete musicSendthread;
        musicSendthread = nullptr;
    }

    QMediaContent content = mPlayList->currentMedia();
    QString filePath = content.canonicalUrl().toLocalFile();

    if (fuTcpServer->socket != nullptr && !filePath.isEmpty()
        && fuTcpServer->socket->state() == QAbstractSocket::ConnectedState) {
        musicSendthread = new MusicSendThread(fuTcpServer->socket, filePath, this);
        musicSendthread->start();
    }
}

// ========== 双击播放 ==========
void MusicWidget::slot_doubleClicked(const QModelIndex &index)
{
    int row = index.row();
    if (row >= 0 && row < mPlayList->mediaCount()) {
        mPlayList->setCurrentIndex(row);
        mPlayer->play();
    }
}

// ========== 总时长变化 ==========
void MusicWidget::slot_durationChanged(qint64 duration)
{
    timeSlider->setMaximum((int)duration);

    int secs = duration / 1000;
    int mins = secs / 60;
    secs = secs % 60;
    mDurationTime = QString("%1:%2")
                    .arg(mins, 2, 10, QChar('0'))
                    .arg(secs, 2, 10, QChar('0'));

    timeLabel->setText(mPositionTime + " / " + mDurationTime);
}

// ========== 播放进度变化 ==========
void MusicWidget::slot_positionChanged(qint64 position)
{
    timeSlider->setSliderPosition((int)position);

    int secs = position / 1000;
    int mins = secs / 60;
    secs = secs % 60;
    mPositionTime = QString("%1:%2")
                    .arg(mins, 2, 10, QChar('0'))
                    .arg(secs, 2, 10, QChar('0'));

    timeLabel->setText(mPositionTime + " / " + mDurationTime);

    updateLrcOfposition(position);
}

// ========== 添加音乐 ==========
void MusicWidget::slot_addMusic()
{
    QStringList fileList = QFileDialog::getOpenFileNames(
        this,
        "选择音乐文件",
        "",
        "MP3 (*.mp3);;WAV (*.wav);;FLAC (*.flac);;所有文件 (*.*)"
    );

    if (fileList.count() < 1) return;

    // 清除初始提示
    if (lyricsList->count() == 1 && lyricsList->item(0)->text() == "（请添加音乐文件）") {
        lyricsList->clear();
    }

    for (const QString &file : fileList) {
        mPlayList->addMedia(QUrl::fromLocalFile(file));
        QFileInfo f(file);
        songListWidget->addItem(f.fileName());
    }

    if (mPlayList->mediaCount() > 0 && mPlayer->state() == QMediaPlayer::StoppedState) {
        mPlayList->setCurrentIndex(0);
        mPlayer->play();
    }
}

// ========== 删除音乐 ==========
void MusicWidget::slot_removeMusic()
{
    int row = songListWidget->currentRow();
    if (row >= 0 && row < mPlayList->mediaCount()) {
        QListWidgetItem *item = songListWidget->takeItem(row);
        delete item;
        mPlayList->removeMedia(row);

        if (mPlayList->isEmpty()) {
            lyricsList->clear();
            lyricsList->addItem("（请添加音乐文件）");
            lyricsList->item(0)->setTextAlignment(Qt::AlignCenter);
            lyricsList->item(0)->setForeground(Qt::gray);
        }
    }
}

// ========== 上一首 ==========
void MusicWidget::slot_prevMusic()
{
    if (mPlayList->isEmpty()) return;
    mPlayList->previous();
    sendCommand(Common::prevMusic);
}
void MusicWidget::prevMusicAfter() {}

// ========== 下一首 ==========
void MusicWidget::slot_nextMusic()
{
    if (mPlayList->isEmpty()) return;
    mPlayList->next();
    sendCommand(Common::nextMusic);
}
void MusicWidget::nextMusicAfter() {}

// ========== 音量控制 ==========
void MusicWidget::slot_changeSound(int value)
{
    mPlayer->setVolume(value);
}

// ========== 歌词解析 ==========
QList<QPair<int, QString>> MusicWidget::parseLrcFile(const QString &lrcFilePath)
{
    QList<QPair<int, QString>> lyricList;

    QFile file(lrcFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "无法打开歌词文件:" << lrcFilePath;
        return lyricList;
    }

    QByteArray data = file.readAll();
    file.close();

    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    QString content = codec->toUnicode(data);
    if (content.contains(QChar(0xFFFD))) {
        codec = QTextCodec::codecForName("GBK");
        content = codec->toUnicode(data);
    }
    if (content.contains(QChar(0xFFFD))) {
        codec = QTextCodec::codecForName("GB2312");
        content = codec->toUnicode(data);
    }

    QRegularExpression timeRegex(R"(\[(\d+):(\d+(?:\.\d+)?)\])");
    const QStringList lines = content.split('\n');

    for (const QString &line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.isEmpty()) continue;

        QRegularExpressionMatchIterator it = timeRegex.globalMatch(trimmed);
        if (!it.hasNext()) continue;

        QRegularExpressionMatch lastMatch;
        while (it.hasNext()) {
            lastMatch = it.next();
        }
        QString lyricText = trimmed.mid(lastMatch.capturedEnd()).trimmed();
        if (lyricText.isEmpty()) continue;

        it = timeRegex.globalMatch(trimmed);
        while (it.hasNext()) {
            QRegularExpressionMatch match = it.next();
            int minutes = match.captured(1).toInt();
            double seconds = match.captured(2).toDouble();
            int totalMs = static_cast<int>(minutes * 60000 + seconds * 1000);
            lyricList.append(qMakePair(totalMs, lyricText));
        }
    }

    std::sort(lyricList.begin(), lyricList.end(),
              [](const QPair<int, QString> &a, const QPair<int, QString> &b) {
                  return a.first < b.first;
              });

    return lyricList;
}

// ========== 加载歌词 ==========
void MusicWidget::loadMusicLrc(int index)
{
    Q_UNUSED(index);

    QMediaContent content = mPlayList->currentMedia();
    QString filePath = content.canonicalUrl().toLocalFile();

    if (filePath.isEmpty()) return;

    QFileInfo fileInfo(filePath);
    QString lrcPath = fileInfo.path() + "/" + fileInfo.baseName() + ".lrc";

    currentLrics = parseLrcFile(lrcPath);

    lyricsList->clear();

    if (currentLrics.isEmpty()) {
        lyricsList->addItem("（暂无歌词）");
        lyricsList->item(0)->setTextAlignment(Qt::AlignCenter);
        lyricsList->item(0)->setForeground(Qt::gray);
        return;
    }

    for (const auto &lrc : currentLrics) {
        QListWidgetItem *item = new QListWidgetItem(lrc.second);
        item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        item->setForeground(Qt::black);
        QFont font = item->font();
        font.setPointSize(12);
        item->setFont(font);
        lyricsList->addItem(item);
    }

    lastHighlightIndex = -1;

    if (mPlayer != nullptr) {
        updateLrcOfposition(mPlayer->position());
    }
}

// ========== 更新歌词高亮 ==========
#include <QLinearGradient>   // 确保已在文件顶端包含

// 文件头部无需添加 QLinearGradient，保留原有头文件即可

#include "MusicWidget.h"
#include <QTextStream>
#include <QDebug>
#include <QRegularExpression>
#include <QAbstractSocket>
#include <QIcon>
#include <QFile>
#include <QFileInfo>
#include <QFileDialog>
#include <QTime>
#include <QTextCodec>
#include <QLinearGradient>   // ★ 新增：支持渐变效果
#include <algorithm>

// ………… 构造函数、析构函数、initMusicWidget 等保持不变 …………

// ========== 更新歌词高亮（彩虹渐变版） ==========
// 文件头部无需添加 QLinearGradient，保留原有头文件即可

void MusicWidget::updateLrcOfposition(qint64 position)
{
    if (currentLrics.isEmpty()) return;

    int currentMs = static_cast<int>(position);
    int currentIndex = -1;
    for (int i = 0; i < currentLrics.size(); i++) {
        if (currentLrics[i].first <= currentMs)
            currentIndex = i;
        else
            break;
    }
    if (currentIndex == -1 && !currentLrics.isEmpty())
        currentIndex = 0;

    if (currentIndex == lastHighlightIndex)
        return;  // 避免重复刷新

    for (int i = 0; i < lyricsList->count() && i < currentLrics.size(); i++) {
        QListWidgetItem *item = lyricsList->item(i);
        if (!item) continue;

        QFont font = item->font();
        if (i == currentIndex) {
            // ★ 淡粉色高亮，加粗加大
            item->setForeground(QColor("#FFB6C1"));   // 浅粉色（LightPink）
            font.setPointSize(18);
            font.setBold(true);
            item->setFont(font);
        } else if (i < currentIndex) {
            // 已播放行：灰色小字
            item->setForeground(QColor("#999999"));
            font.setPointSize(10);
            font.setBold(false);
            item->setFont(font);
        } else {
            // 未播放行：黑色中字
            item->setForeground(Qt::black);
            font.setPointSize(12);
            font.setBold(false);
            item->setFont(font);
        }
    }

    // 自动滚动到当前行
    if (currentIndex >= 0 && currentIndex < lyricsList->count()) {
        lyricsList->scrollToItem(lyricsList->item(currentIndex),
                                 QAbstractItemView::PositionAtCenter);
    }
    lastHighlightIndex = currentIndex;
}
void MusicWidget::playMusiccAfter()
{
    if (mPlayer->state() == QMediaPlayer::PlayingState) {
        playButton->setIcon(QIcon(":/images/bfzn_003.png"));
        isPlay = true;
    } else {
        playButton->setIcon(QIcon(":/images/bfzn_004.png"));
        isPlay = false;
    }
}
