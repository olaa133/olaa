#ifndef CAMERAWIDGET_H
#define CAMERAWIDGET_H

#include <QWidget>
#include <QCamera>
#include <QCameraImageCapture>
#include <QCameraViewfinder>
#include <QCameraInfo>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFrame>
#include <QStackedLayout>

class CameraWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CameraWidget(QWidget *parent = nullptr);
    ~CameraWidget();

private slots:
    void on_btnStartCamera_clicked();
    void on_btnStopCamera_clicked();
    void on_btnCapture_clicked();
    void on_btnSelectPath_clicked();
    void on_btnExit_clicked();
    void onImageCaptured(int id, const QImage &img);

private:
    void initUI();
    void refreshCameraList();

private:
    QCamera *m_cam = nullptr;
    QCameraImageCapture *m_imgCapture = nullptr;
    QCameraViewfinder *m_viewFinder = nullptr;

    QComboBox *m_comboCamera;
    QPushButton *m_btnStartCamera;
    QPushButton *m_btnStopCamera;
    QPushButton *m_btnCapture;
    QPushButton *m_btnSelectPath;
    QPushButton *m_btnExit;
    QLabel *m_labelPreview;          // 保留为 QLabel，用于显示占位文字（容器改为内部 QFrame）
    QLabel *m_labelCapturedImage;
    QLineEdit *m_editOutputFile;
};

#endif // CAMERAWIDGET_H
