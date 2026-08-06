#include "FuTcpServer.h"
#include "FurnitureWidget.h"
#include "common.h"
#include <QDebug>

// 静态变量初始化，初始赋值nullptr
FuTcpServer *FuTcpServer::fuTcpServer = nullptr;

// 私有构造
FuTcpServer::FuTcpServer(QObject *parent)
    : QObject(parent)
{
    socket = nullptr;
    sending = false;
    server = nullptr;
    m_timer = nullptr;
    initServer();
}

// 【核心修复】安全单例，判断空再创建
FuTcpServer* FuTcpServer::getTcpServer(){
    if (fuTcpServer == nullptr)
    {
        // 这里必须new，之前代码有可能分支跳过创建
        fuTcpServer = new FuTcpServer(nullptr);
        qDebug() << "单例创建成功，地址：" << fuTcpServer;
    }
    return fuTcpServer;
}

void FuTcpServer::initServer(){
    this->server = new QTcpServer(this);
    if(!this->server->listen(QHostAddress(this->ip),this->port)){
        QMessageBox::critical(nullptr,"server listen error","check ip or port",QMessageBox::Ok,QMessageBox::Cancel);
    }
    connect(server,&QTcpServer::newConnection,this,&FuTcpServer::slot_newConnection);
}

void FuTcpServer::slot_newConnection(){
    if(this->server->hasPendingConnections()){
        this->socket = this->server->nextPendingConnection();
        connect(socket,&QTcpSocket::disconnected,this,&FuTcpServer::slot_closeConnection);
        connect(socket,&QTcpSocket::readyRead,this,&FuTcpServer::slot_readData);
        emit signal_readData();
        QMessageBox::information(nullptr,"connect","连接成功",QMessageBox::Ok);
        startTimer();
        flush();
    }
}

void FuTcpServer::slot_closeConnection(){
    if(socket){
        socket->close();
        socket->deleteLater();
        socket = nullptr;
    }
    sending = false;
}

void FuTcpServer::slot_readData()
{
    if(this->socket == nullptr) return;
    QByteArray data = this->socket->readAll();
    QString str = QString::fromUtf8(data).trimmed();
    qDebug() << "收到下位原始数据：" << str;
    if(str.isEmpty()) return;

    // 客厅温度 -301
    if(str.contains("-301")){
        QString temp = str.left(str.indexOf("-"));
        if(m_furnitureWidget)
        {
            m_furnitureWidget->setLivingRoomTemp(temp + "℃");
            qDebug() << "更新客厅温度：" << temp;
        }
        // 单独一行发送
        if(socket && socket->state() == QTcpSocket::ConnectedState)
        {
            socket->write(("客厅温度:" + temp + "\n").toUtf8());
        }
    }
    // 客厅湿度 -302
    if(str.contains("-302")){
        QString humidity = str.left(str.indexOf("-"));
        if(m_furnitureWidget)
        {
            m_furnitureWidget->setLivingRoomHumidity(humidity + "%");
            qDebug() << "更新客厅湿度：" << humidity;
        }
        if(socket && socket->state() == QTcpSocket::ConnectedState)
        {
            socket->write(("客厅湿度:" + humidity + "\n").toUtf8());
        }
    }
    // 主卧温度 -303
    if(str.contains("-303")){
        QString temp = str.left(str.indexOf("-"));
        if(m_furnitureWidget)
        {
            m_furnitureWidget->setMasterRoomTemp(temp + "℃");
            qDebug() << "更新主卧温度：" << temp;
        }
        if(socket && socket->state() == QTcpSocket::ConnectedState)
        {
            socket->write(("主卧温度:" + temp + "\n").toUtf8());
        }
    }
    // 主卧湿度 -304
    if(str.contains("-304")){
        QString humidity = str.left(str.indexOf("-"));
        if(m_furnitureWidget)
        {
            m_furnitureWidget->setMasterRoomHumidity(humidity + "%");
            qDebug() << "更新主卧湿度：" << humidity;
        }
        if(socket && socket->state() == QTcpSocket::ConnectedState)
        {
            socket->write(("主卧湿度:" + humidity + "\n").toUtf8());
        }
    }
    // 跳过回执判断（之前已移除sending锁）
    // 设备控制指令解析
    int recvCmd = str.toInt();
    this->command = recvCmd;
    syncUiByCmd(recvCmd);
    cmdQueue.enqueue(recvCmd);
    flush();
    emit signal_readData();
}

void FuTcpServer::syncUiByCmd(int cmd)
{
    qDebug()<<"远端同步指令："<<cmd;
    qDebug()<<"界面指针地址："<<m_furnitureWidget;
    if(!m_furnitureWidget)
    {
        qDebug()<<"错误：界面指针为空";
        return;
    }
    FurnitureWidget *w = m_furnitureWidget;

    switch(cmd)
    {
        // 厨房灯
        case Common::kitchenLampOpen:
            w->isKitchenLamp = true;
            w->kitchenLampAfter();
            break;
        case Common::kitchenLampClose:
            w->isKitchenLamp = false;
            w->kitchenLampAfter();
            break;

        // 厨房油烟机
        case Common::kitchenVentilatorClose:
            w->m_kitchenVentilatorLevel = 0;
            w->kitchenVentilatorAfter();
            break;
        case Common::kitchenVentilatorOpen:
            w->m_kitchenVentilatorLevel = 1;
            w->kitchenVentilatorAfter();
            break;
        case Common::kitchenVentilatorChange:
            w->m_kitchenVentilatorLevel = 2;
            w->kitchenVentilatorAfter();
            break;

        // 餐厅灯
        case Common::diningRoomLampOpen:
            w->isDiningRoomLamp = true;
            w->diningRoomLampAfter();
            break;
        case Common::diningRoomLampClose:
            w->isDiningRoomLamp = false;
            w->diningRoomLampAfter();
            break;

        // 卫生间灯
        case Common::toiletLampOpen:
            w->isToiletLamp = true;
            w->toiletLampAfter();
            break;
        case Common::toiletLampClose:
            w->isToiletLamp = false;
            w->toiletLampAfter();
            break;

        // 次卧灯
        case Common::secondBedroomLampOpen:
            w->isSecondBedroomLamp = true;
            w->secondBedroomLampAfter();
            break;
        case Common::secondBedroomLampClose:
            w->isSecondBedroomLamp = false;
            w->secondBedroomLampAfter();
            break;

        // 书房灯
        case Common::studyRoomLampOpen:
            w->isStudyRoomLamp = true;
            w->studyRoomLampAfter();
            break;
        case Common::studyRoomLampClose:
            w->isStudyRoomLamp = false;
            w->studyRoomLampAfter();
            break;

        // 书房空调
        case Common::studyRoomAirClose:
            w->m_studyRoomAirLevel = 0;
            w->studyRoomAirAfter();
            break;
        case Common::studyRoomAirOpen:
            w->m_studyRoomAirLevel = 1;
            w->studyRoomAirAfter();
            break;
        case Common::studyRoomAirChange:
            w->m_studyRoomAirLevel = 2;
            w->studyRoomAirAfter();
            break;

        // 客厅灯
        case Common::livingRoomLampOpen:
            w->isLivingRoomLamp = true;
            w->livingRoomLampAfter();
            break;
        case Common::livingRoomLampClose:
            w->isLivingRoomLamp = false;
            w->livingRoomLampAfter();
            break;

        // 客厅空调
        case Common::livingRoomAirClose:
            w->m_livingRoomAirLevel = 0;
            w->livingRoomAirAfter();
            break;
        case Common::livingRoomAirOpen:
            w->m_livingRoomAirLevel = 1;
            w->livingRoomAirAfter();
            break;
        case Common::livingRoomAirChange:
            w->m_livingRoomAirLevel = 2;
            w->livingRoomAirAfter();
            break;

        // 主卧灯
        case Common::masterBedroomLampOpen:
            w->isMasterBedroomLamp = true;
            w->masterBedroomLampAfter();
            break;
        case Common::masterBedroomLampClose:
            w->isMasterBedroomLamp = false;
            w->masterBedroomLampAfter();
            break;

        // 主卧空调
        case Common::masterBedAirClose:
            w->m_masterBedroomAirLevel = 0;
            w->masterBedroomAirAfter();
            break;
        case Common::masterBedAirOpen:
            w->m_masterBedroomAirLevel = 1;
            w->masterBedroomAirAfter();
            break;
        case Common::masterBedAirChange:
            w->m_masterBedroomAirLevel = 2;
            w->masterBedroomAirAfter();
            break;

        default:
            qDebug()<<"收到未知指令，无匹配设备";
            break;
    }
}
void FuTcpServer::setFurnitureWidget(FurnitureWidget *widget)
{
    this->m_furnitureWidget = widget;
}

void FuTcpServer::sendCommand(int cmd)
{
    qDebug() << "[发送入口] 指令:" << cmd;
    command = cmd;
    cmdQueue.enqueue(cmd);
    flush();
}

void FuTcpServer::flush()
{
    if(!socket || socket->state() != QTcpSocket::ConnectedState || cmdQueue.isEmpty())
    {
        qDebug() << "发送阻塞：socket空/未连接/队列为空";
        return;
    }
    int sendCmd = cmdQueue.dequeue();
    QString str = QString::number(sendCmd) + "\n";
    socket->write(str.toUtf8());
    socket->flush();
    qDebug() << "已发送TCP:" << sendCmd;
    flush(); // 递归继续发队列剩余指令
}

void FuTcpServer::notifyReplyReceived()
{
    sending = false;
    flush();
}

void FuTcpServer::slot_sendTempHumidity()
{
    if(this->socket == nullptr || socket->state() != QTcpSocket::ConnectedState) {
        qDebug() << "【服务端】客户端未连接";
        return;
    }
    int cmdList[] = {422, 423, 424, 425};
    int cmd = cmdList[m_sendIndex];
    sendCommand(cmd);
    m_sendIndex++;
    if(m_sendIndex >= 4){
        m_sendIndex = 0;
    }
}

void FuTcpServer::startTimer()
{
    if(m_timer == nullptr){
        m_timer = new QTimer(this);
        connect(m_timer,&QTimer::timeout,this,&FuTcpServer::slot_sendTempHumidity);
        m_timer->start(5000);
        qDebug() << "温湿度定时器启动";
    }
}
void FurnitureWidget::setLivingRoomTemp(const QString &temp)
{
    if(livingRoomTempEdit)
        livingRoomTempEdit->setText(temp);
}

void FurnitureWidget::setLivingRoomHumidity(const QString &humidity)
{
    if(livingRoomHumidityEdit)
        livingRoomHumidityEdit->setText(humidity);
}

void FurnitureWidget::setMasterRoomTemp(const QString &temp)
{
    if(masterRoomTempEdit)
        masterRoomTempEdit->setText(temp);
}

void FurnitureWidget::setMasterRoomHumidity(const QString &humidity)
{
    if(masterRoomHumidityEdit)
        masterRoomHumidityEdit->setText(humidity);
}
