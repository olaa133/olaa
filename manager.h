#ifndef MANAGER_H
#define MANAGER_H
#include <QWidget>
#include <QTabWidget>
#include <QDebug>
#include "common.h"
#include "FurnitureWidget.h"
#include "FuTcpServer.h"
#include "camerawidget.h"
#include "musicwidget.h"
#include <QFileDialog>
#include "tcpclientwidget.h"
#include "videoplaywidget.h"
#include "mytext.h"

class Manager : public QWidget
{
    Q_OBJECT
public:
    explicit Manager(QWidget *parent = 0);
    FuTcpServer *fuTcpServer;
    FurnitureWidget *furnitureWidget;
    CameraWidget *camerawidgat;
    MusicWidget *musicwidget;
    TcpClientWidget *m_clientWin;
    VideoGui *videoGui; // 播放器成员变量
    MyText *textEditor;
public slots:
    void slot_openClientWin();
    void slot_readData();
};
#endif // MANAGER_H
