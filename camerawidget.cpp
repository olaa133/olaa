#include "camerawidget.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QDateTime>
#include <QDebug>
#include <QDir>

CameraWidget::CameraWidget(QWidget *parent) :
    QWidget(parent)
{
    initUI();
    refreshCameraList();
}

CameraWidget::~CameraWidget()
{
    if(m_cam){
        m_cam->stop();
        delete m_cam;
        m_cam = nullptr;
    }
    if(m_imgCapture){
        delete m_imgCapture;
        m_imgCapture = nullptr;
    }
}

void CameraWidget::initUI()
{
    // ==================== 窗口基本属性 ====================
    this->setWindowTitle("摄像头控制");
    this->setMinimumSize(920, 650);   // 适配正方形布局的最小尺寸
    this->resize(960, 700);

    // ==================== 全局样式表 ====================
    this->setStyleSheet(
        "QGroupBox {"
        "   font-weight: bold;"
        "   border: 1px solid #cccccc;"
        "   border-radius: 5px;"
        "   margin-top: 10px;"
        "   padding-top: 10px;"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   left: 10px;"
        "   padding: 0 5px 0 5px;"
        "}"
        "QPushButton {"
        "   background-color: #f0f0f0;"
        "   border: 1px solid #aaaaaa;"
        "   border-radius: 4px;"
        "   padding: 5px 15px;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   background-color: #e0e0e0;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #d0d0d0;"
        "}"
        "QPushButton:disabled {"
        "   background-color: #f8f8f8;"
        "   color: #aaaaaa;"
        "}"
        "QComboBox {"
        "   border: 1px solid #aaaaaa;"
        "   border-radius: 3px;"
        "   padding: 3px 8px;"
        "   min-width: 120px;"
        "}"
        "QLineEdit {"
        "   border: 1px solid #aaaaaa;"
        "   border-radius: 3px;"
        "   padding: 4px 8px;"
        "   background-color: #ffffff;"
        "}"
    );

    // ==================== 摄像头设备选择 ====================
    QLabel *labelCamera = new QLabel("摄像头设备：");
    m_comboCamera = new QComboBox();

    QHBoxLayout *cameraLayout = new QHBoxLayout();
    cameraLayout->addWidget(labelCamera);
    cameraLayout->addWidget(m_comboCamera);
    cameraLayout->addStretch();

    // ==================== 功能按钮组 ====================
    QGroupBox *btnGroup = new QGroupBox("控制");
    m_btnStartCamera = new QPushButton("开启摄像头");
    m_btnStopCamera = new QPushButton("关闭摄像头");
    m_btnCapture = new QPushButton("抓图");
    m_btnSelectPath = new QPushButton("视频保存文件");
    m_btnExit = new QPushButton("退出");

    m_btnStopCamera->setEnabled(false);
    m_btnCapture->setEnabled(false);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(m_btnStartCamera);
    btnLayout->addWidget(m_btnStopCamera);
    btnLayout->addWidget(m_btnCapture);
    btnLayout->addWidget(m_btnSelectPath);
    btnLayout->addWidget(m_btnExit);
    btnLayout->addStretch();
    btnGroup->setLayout(btnLayout);

    // ==================== 摄像头参数组（独立一行） ====================
    QGroupBox *paramGroup = new QGroupBox("摄像头参数");
    QLabel *labelSave = new QLabel("视频保存文件");
    m_editOutputFile = new QLineEdit();
    m_editOutputFile->setPlaceholderText("请选择保存目录...");
    m_editOutputFile->setText(QDir::currentPath() + "/captures");
    m_editOutputFile->setReadOnly(true);

    QHBoxLayout *saveLayout = new QHBoxLayout();
    saveLayout->addWidget(labelSave);
    saveLayout->addWidget(m_editOutputFile);

    QLabel *labelSupport = new QLabel("支持抓图格式：JPG、PNG");
    labelSupport->setStyleSheet("color: #666666;");

    QVBoxLayout *paramLayout = new QVBoxLayout();
    paramLayout->addLayout(saveLayout);
    paramLayout->addWidget(labelSupport);
    paramGroup->setLayout(paramLayout);

    // ==================== 实时预览组（正方形） ====================
    QGroupBox *previewGroup = new QGroupBox("实时预览");
    QFrame *previewFrame = new QFrame();
    previewFrame->setStyleSheet(
        "background-color: black; border: 2px solid #cccccc; border-radius: 5px;"
    );
    previewFrame->setFixedSize(400, 400);   // 固定正方形尺寸

    // 使用 QStackedLayout 叠加取景器与提示文字
    QStackedLayout *stackLayout = new QStackedLayout(previewFrame);
    stackLayout->setStackingMode(QStackedLayout::StackAll);

    m_viewFinder = new QCameraViewfinder(this);
    stackLayout->addWidget(m_viewFinder);

    m_labelPreview = new QLabel("摄像头预览区域");
    m_labelPreview->setAlignment(Qt::AlignCenter);
    m_labelPreview->setStyleSheet(
        "color: white; background-color: transparent; font-size: 16px;"
    );
    stackLayout->addWidget(m_labelPreview);

    QVBoxLayout *previewLayout = new QVBoxLayout();
    previewLayout->addWidget(previewFrame, 0, Qt::AlignCenter);
    previewGroup->setLayout(previewLayout);

    // ==================== 抓取图片组（正方形） ====================
    QGroupBox *captureGroup = new QGroupBox("抓取图片");
    m_labelCapturedImage = new QLabel();
    m_labelCapturedImage->setStyleSheet(
        "background-color: #f5f5f5; border: 2px solid #cccccc; border-radius: 4px;"
    );
    m_labelCapturedImage->setAlignment(Qt::AlignCenter);
    m_labelCapturedImage->setFixedSize(400, 400);   // 固定正方形尺寸
    m_labelCapturedImage->setText("等待抓图...");
    m_labelCapturedImage->setScaledContents(true);   // 图片缩放拉伸填满正方形

    QVBoxLayout *captureLayout = new QVBoxLayout();
    captureLayout->addWidget(m_labelCapturedImage, 0, Qt::AlignCenter);
    captureGroup->setLayout(captureLayout);

    // ==================== 主体布局（两个正方形区域并排） ====================
    QHBoxLayout *contentLayout = new QHBoxLayout();
    contentLayout->addWidget(previewGroup, 1, Qt::AlignCenter);
    contentLayout->addWidget(captureGroup, 1, Qt::AlignCenter);
    contentLayout->setSpacing(20);

    // ==================== 主布局垂直组合 ====================
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(cameraLayout);
    mainLayout->addWidget(btnGroup);
    mainLayout->addWidget(paramGroup);      // 参数组独立一行
    mainLayout->addLayout(contentLayout);   // 两个正方形区域
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(10);

    this->setLayout(mainLayout);

    // ==================== 信号槽连接（原封不动） ====================
    connect(m_btnStartCamera, &QPushButton::clicked,
            this, &CameraWidget::on_btnStartCamera_clicked);
    connect(m_btnStopCamera, &QPushButton::clicked,
            this, &CameraWidget::on_btnStopCamera_clicked);
    connect(m_btnCapture, &QPushButton::clicked,
            this, &CameraWidget::on_btnCapture_clicked);
    connect(m_btnSelectPath, &QPushButton::clicked,
            this, &CameraWidget::on_btnSelectPath_clicked);
    connect(m_btnExit, &QPushButton::clicked,
            this, &CameraWidget::on_btnExit_clicked);
}

// ==================== 以下成员函数全部保持原样，未做任何修改 ====================
void CameraWidget::refreshCameraList()
{
    m_comboCamera->clear();
    QList<QCameraInfo> devList = QCameraInfo::availableCameras();
    for(auto &info : devList){
        m_comboCamera->addItem(info.description(), info.deviceName());
    }
}

void CameraWidget::on_btnStartCamera_clicked()
{
    if(m_cam){
        QMessageBox::information(this, "提示", "摄像头已开启");
        return;
    }
    QByteArray devId = m_comboCamera->currentData().toByteArray();
    QCameraInfo camInfo(devId);
    m_cam = new QCamera(camInfo, this);
    m_cam->setViewfinder(m_viewFinder);
    m_imgCapture = new QCameraImageCapture(m_cam);
    connect(m_imgCapture, &QCameraImageCapture::imageCaptured,
            this, &CameraWidget::onImageCaptured);
    m_cam->start();
    m_btnStartCamera->setEnabled(false);
    m_btnStopCamera->setEnabled(true);
    m_btnCapture->setEnabled(true);
    m_labelPreview->setText("");
}

void CameraWidget::on_btnStopCamera_clicked()
{
    if(m_cam){
        m_cam->stop();
        delete m_cam;
        m_cam = nullptr;
    }
    if(m_imgCapture){
        delete m_imgCapture;
        m_imgCapture = nullptr;
    }
    m_labelPreview->setText("摄像头预览区域");
    m_btnStartCamera->setEnabled(true);
    m_btnStopCamera->setEnabled(false);
    m_btnCapture->setEnabled(false);
}

void CameraWidget::on_btnCapture_clicked()
{
    if(!m_cam || !m_imgCapture){
        QMessageBox::warning(this, "警告", "请先开启摄像头！");
        return;
    }
    QString saveDir = m_editOutputFile->text();
    QDir dir(saveDir);
    if(!dir.exists()){
        dir.mkpath(saveDir);
    }
    m_imgCapture->capture();
}

void CameraWidget::onImageCaptured(int id, const QImage &img)
{
    Q_UNUSED(id);
    m_labelCapturedImage->setPixmap(QPixmap::fromImage(img));
    QString saveDir = m_editOutputFile->text();
    if(saveDir.isEmpty()){
        saveDir = QFileDialog::getExistingDirectory(this, "选择保存文件夹");
        if(saveDir.isEmpty()) return;
        m_editOutputFile->setText(saveDir);
    }
    QDir dir(saveDir);
    if(!dir.exists()){
        dir.mkpath(saveDir);
    }
    QString fileName = QString("%1/cam_%2.jpg")
            .arg(saveDir)
            .arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss"));
    if(img.save(fileName, "jpg")){
        qDebug() << "图片已保存:" << fileName;
    } else {
        QMessageBox::warning(this, "错误", "图片保存失败！");
    }
}

void CameraWidget::on_btnSelectPath_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, "选择图片保存目录");
    if(!dir.isEmpty()){
        m_editOutputFile->setText(dir);
        QDir d(dir);
        if(!d.exists()){
            d.mkpath(dir);
        }
    }
}

void CameraWidget::on_btnExit_clicked()
{
    if(m_cam){
        m_cam->stop();
        delete m_cam;
        m_cam = nullptr;
    }
    if(m_imgCapture){
        delete m_imgCapture;
        m_imgCapture = nullptr;
    }
    this->close();
}
