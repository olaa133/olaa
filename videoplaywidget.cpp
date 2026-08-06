#include "videoplaywidget.h"
#include <QFontMetrics>

VideoGui::VideoGui(QWidget *parent) : QWidget(parent)
{
    // 限制窗口最小尺寸，防止界面压缩变形
    this->setMinimumSize(720, 480);
    initUI();

    // 直接调用父类QWidget的setStyleSheet，移除自定义函数
    this->setStyleSheet(R"(
        QPushButton {
            min-width: 80px;
            min-height: 28px;
            border: 1px solid #bbbbbb;
            border-radius: 4px;
            background-color: #f8f8f8;
        }
        QPushButton:hover {
            background-color: #e8f0fe;
            border-color: #66a8ff;
        }
        QPushButton:disabled {
            color: #aaaaaa;
            background-color: #f0f0f0;
            border-color: #dddddd;
        }
        /* 进度滑块样式 */
        #sliderPosition::groove:horizontal {
            height: 6px;
            background: #e0e0e0;
            border-radius: 3px;
        }
        #sliderPosition::handle:horizontal {
            width: 12px;
            height: 12px;
            margin: -3px 0;
            border-radius: 6px;
            background: #2185d0;
        }
        #sliderPosition::sub-page:horizontal {
            background: #2185d0;
            border-radius: 3px;
        }
        /* 音量滑块 */
        #sliderVolumn_3::groove:horizontal {
            height: 4px;
            background: #e0e0e0;
            border-radius: 2px;
        }
        #sliderVolumn_3::handle:horizontal {
            width: 10px;
            height: 10px;
            margin: -3px 0;
            border-radius: 5px;
            background: #34c759;
        }
        #sliderVolumn_3::sub-page:horizontal {
            background: #34c759;
            border-radius: 2px;
        }
        /* 文件名标签背景 */
        #labCurMedia {
            padding: 4px 8px;
            border: 1px solid #e5e5e5;
            border-radius: 4px;
            background-color: #fafafa;
        }
        #label_curPlayTime {
            font-family: Consolas, monospace;
            min-width: 90px;
            text-align: right;
        }
    )");
    // 设置控件ObjectName，样式表通过ID匹配
    sliderPosition->setObjectName("sliderPosition");
    sliderVolumn_3->setObjectName("sliderVolumn_3");
    labCurMedia->setObjectName("labCurMedia");
    label_curPlayTime->setObjectName("label_curPlayTime");

    mPlayer = new QMediaPlayer(this);
    mPlayer->setVideoOutput(videoWidget);
    mPlayer->setVolume(10);
    sliderVolumn_3->setValue(mPlayer->volume());
    m_isMute = mPlayer->isMuted();
    btnSound->setText(m_isMute ? "取消静音" : "静音");

    // 播放器信号绑定
    connect(mPlayer, &QMediaPlayer::stateChanged, this, &VideoGui::slot_stateChange);
    connect(mPlayer, &QMediaPlayer::durationChanged, this, &VideoGui::slot_durationChange);
    connect(mPlayer, &QMediaPlayer::positionChanged, this, &VideoGui::slot_positionChange);
    // 按钮信号
    connect(btnOpenFile, &QPushButton::clicked, this, &VideoGui::on_btnOpenFile_clicked);
    connect(btnPlay, &QPushButton::clicked, this, &VideoGui::on_btnPlay_clicked);
    connect(btnPause, &QPushButton::clicked, this, &VideoGui::on_btnPause_clicked);
    connect(btnStop, &QPushButton::clicked, this, &VideoGui::on_btnStop_clicked);
    connect(btnSound, &QPushButton::clicked, this, &VideoGui::on_btnSound_clicked);
    connect(sliderPosition, &QSlider::sliderMoved, this, &VideoGui::on_sliderPosition_sliderMoved);
    connect(sliderVolumn_3, &QSlider::valueChanged, mPlayer, &QMediaPlayer::setVolume);
}
VideoGui::~VideoGui()
{
}

// 统一美化样式


void VideoGui::initUI()
{
    videoWidget = new MyVideoWidget;
    videoWidget->setMinimumHeight(300); // 视频区域最小高度

    btnOpenFile = new QPushButton("打开文件");
    btnPlay = new QPushButton("播放");
    btnPause = new QPushButton("暂停");
    btnStop = new QPushButton("停止");
    btnSound = new QPushButton("静音");

    sliderPosition = new QSlider(Qt::Horizontal);
    sliderPosition->setMinimumHeight(20); // 进度条区域高度更大

    sliderVolumn_3 = new QSlider(Qt::Horizontal);
    sliderVolumn_3->setRange(0, 100);
    sliderVolumn_3->setFixedWidth(100); // 音量滑块固定宽度，不拉伸

    labCurMedia = new QLabel("未选择视频");
    label_curPlayTime = new QLabel("0:00/0:00");

    // 顶部控制栏布局，增加左右边距
    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->setContentsMargins(8, 4, 8, 4);
    btnLayout->setSpacing(10);
    btnLayout->addWidget(btnOpenFile);
    btnLayout->addWidget(btnPlay);
    btnLayout->addWidget(btnPause);
    btnLayout->addWidget(btnStop);
    btnLayout->addStretch(1); // 弹簧把音量控件挤到右侧
    btnLayout->addWidget(new QLabel("音量"));
    btnLayout->addWidget(sliderVolumn_3);
    btnLayout->addWidget(btnSound);

    // 进度条布局，增加左右边距
    QHBoxLayout *posLayout = new QHBoxLayout;
    posLayout->setContentsMargins(8, 2, 8, 2);
    posLayout->addWidget(sliderPosition);

    // 底部信息栏
    QHBoxLayout *infoLayout = new QHBoxLayout;
    infoLayout->setContentsMargins(8, 4, 8, 4);
    infoLayout->setSpacing(10);
    infoLayout->addWidget(labCurMedia);
    infoLayout->addStretch();
    infoLayout->addWidget(label_curPlayTime);

    // 主布局全局边距、间距放大
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(12);
    mainLayout->addLayout(btnLayout);
    mainLayout->addWidget(videoWidget);
    mainLayout->addLayout(posLayout);
    mainLayout->addLayout(infoLayout);
}

QString VideoGui::timeFormat(qint64 ms)
{
    int secs = ms / 1000;
    int mins = secs / 60;
    secs = secs % 60;
    return QString("%1:%2").arg(mins).arg(secs, 2, 10, QChar('0'));
}

void VideoGui::slot_stateChange(QMediaPlayer::State state)
{
    bool isPlaying = (state == QMediaPlayer::PlayingState);
    bool isPaused  = (state == QMediaPlayer::PausedState);
    bool isStopped = (state == QMediaPlayer::StoppedState);
    btnPlay->setEnabled(isPaused || isStopped);
    btnPause->setEnabled(isPlaying);
    btnStop->setEnabled(isPlaying || isPaused);
}

void VideoGui::slot_durationChange(qint64 duration)
{
    sliderPosition->setMaximum(duration);
    mDuration = timeFormat(duration);
    label_curPlayTime->setText(mPosition + "/" + mDuration);
}

void VideoGui::slot_positionChange(qint64 position)
{
    sliderPosition->blockSignals(true);
    sliderPosition->setSliderPosition(position);
    sliderPosition->blockSignals(false);
    mPosition = timeFormat(position);
    label_curPlayTime->setText(mPosition + "/" + mDuration);
}

void VideoGui::on_btnOpenFile_clicked()
{
    // 默认打开视频目录，优化文件筛选
    QString path = QFileDialog::getOpenFileName(
        this,
        "选择视频文件",
        QDir::homePath(),
        "视频文件 (*.mp4 *.avi *.mov *.mkv);;所有文件 (*.*)"
    );
    if (path.isEmpty())
        return;
    filePath = path;
    mPlayer->setMedia(QUrl::fromLocalFile(filePath));
    mPlayer->play();
    QFileInfo fileInfo(filePath);
    labCurMedia->setText(fileInfo.fileName());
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
    m_isMute = !m_isMute;
    mPlayer->setMuted(m_isMute);
    // 切换按钮文字，直观显示静音状态
    btnSound->setText(m_isMute ? "取消静音" : "静音");
}

void VideoGui::on_sliderPosition_sliderMoved(int position)
{
    mPlayer->setPosition(position);
}
