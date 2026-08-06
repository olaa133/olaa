#include "manager.h"

Manager::Manager(QWidget *parent) : QWidget(parent)
{
    this->setWindowIcon(QIcon(":/images/smartHome.ico"));
    this->setFixedSize(1800 , 1000);
    //单例获取服务端
    this->fuTcpServer = FuTcpServer::getTcpServer();
    this->connect(this->fuTcpServer,SIGNAL(signal_readData()),this,SLOT(slot_readData()));

    // 顶部增加打开客户端按钮
    QPushButton *btnOpenClient = new QPushButton("打开独立下位机客户端窗口", this);
    btnOpenClient->setFixedHeight(40);
    btnOpenClient->setStyleSheet("font-size:14px; font-weight:bold;");
    connect(btnOpenClient, &QPushButton::clicked, this, &Manager::slot_openClientWin);

    QTabWidget *tabWidget = new QTabWidget;
    this->furnitureWidget = new FurnitureWidget;
    tabWidget->addTab(this->furnitureWidget,"智能家居(服务端)");
    this->camerawidgat = new CameraWidget;
    tabWidget->addTab(this->camerawidgat,"视频监控");
    this->musicwidget = new MusicWidget;
    tabWidget->addTab(this->musicwidget,"音乐播放器");
    // 本地视频播放器Tab
    this->videoGui = new VideoGui();
    tabWidget->addTab(this->videoGui, "本地视频播放器");
    this->textEditor = new MyText();
    tabWidget->addTab(textEditor, "文本编辑器");

    // 垂直布局：按钮 + Tab
    QVBoxLayout *mainVBlayout = new QVBoxLayout;
    mainVBlayout->addWidget(btnOpenClient);
    mainVBlayout->addWidget(tabWidget);
    this->setLayout(mainVBlayout);
    this->fuTcpServer->setFurnitureWidget(this->furnitureWidget);

    // 客户端窗口指针初始化为空
    m_clientWin = nullptr;
}
void Manager::slot_openClientWin()
{
    // 如果窗口已创建且没关闭，直接前置到桌面最前
    if(m_clientWin != nullptr && m_clientWin->isVisible())
    {
        m_clientWin->raise();
        m_clientWin->activateWindow();
        return;
    }
    // 新建独立顶层窗口，parent=nullptr 代表独立窗口
    m_clientWin = new TcpClientWidget(nullptr);
    m_clientWin->setWindowTitle("独立模拟下位机客户端");
    m_clientWin->resize(650, 420);
    m_clientWin->show();
}
//读数据
void Manager::slot_readData(){
    QByteArray array = this->fuTcpServer->socket->readAll();
    // 修复：去除首尾空格、换行、回车
    QString str = QString::fromUtf8(array).trimmed();
    if(str.contains("-301")){
        QString temp = str.left(str.indexOf("-"));
        this->furnitureWidget->setLivingRoomTemp(temp);
        return;
    }
    else if(str.contains("-302")){
        QString humidity = str.left(str.indexOf("-"));
        this->furnitureWidget->setLivingRoomHumidity(humidity);
        return;
    }
    else if(str.contains("-303")){
        QString temp = str.left(str.indexOf("-"));
        this->furnitureWidget->setMasterRoomTemp(temp);
        return;
    }
    else if(str.contains("-304")){
        QString humidity = str.left(str.indexOf("-"));
        this->furnitureWidget->setMasterRoomHumidity(humidity);
        return;
    }
    // 回执严格匹配纯1
    if(str == "1"){
        switch (this->fuTcpServer->command) {
        case Common::kitchenLampOpen:
            this->furnitureWidget->kitchenLampAfter();
            break;
        case Common::kitchenLampClose:
            this->furnitureWidget->kitchenLampAfter();
            break;
        case Common::diningRoomLampOpen:
            this->furnitureWidget->diningRoomLampAfter();
            break;
        case Common::diningRoomLampClose:
            this->furnitureWidget->diningRoomLampAfter();
            break;
        case Common::toiletLampOpen:
            this->furnitureWidget->toiletLampAfter();
            break;
        case Common::toiletLampClose:
            this->furnitureWidget->toiletLampAfter();
        case Common::secondBedroomLampOpen:
            this->furnitureWidget->secondBedroomLampAfter();
            break;
        case Common::secondBedroomLampClose:
            this->furnitureWidget->secondBedroomLampAfter();
        case Common::studyRoomLampOpen:
            this->furnitureWidget->studyRoomLampAfter();
            break;
        case Common::studyRoomLampClose:
            this->furnitureWidget->studyRoomLampAfter();
            break;
        case Common::livingRoomLampOpen:
            this->furnitureWidget->livingRoomLampAfter();
            break;
        case Common::livingRoomLampClose:
            this->furnitureWidget->livingRoomLampAfter();
            break;
        case Common::masterBedroomLampOpen:
            this->furnitureWidget->masterBedroomLampAfter();
            break;
        case Common::masterBedroomLampClose:
            this->furnitureWidget->masterBedroomLampAfter();
            break;
        default:
            break;
        }
        this->fuTcpServer->command = 0; // 清空指令，防止复用
    }
}
