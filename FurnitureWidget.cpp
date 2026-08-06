#include "FurnitureWidget.h"
#include <QPixmap>
#include <QDebug>
FurnitureWidget::FurnitureWidget(QWidget *parent)
    : QWidget(parent)
{
    resize(1800, 1000);
    fuTcpServer = FuTcpServer::getTcpServer();
    qDebug() << "获取单例地址：" << fuTcpServer;
    fuTcpServer->setFurnitureWidget(this);
    QLabel *corridorLabel = new QLabel("楼道", this);
    corridorLabel->setGeometry(20, 20, 60, 30);
    corridorLabel->setStyleSheet("font-weight: bold; font-size: 16px; color: #333;");
    //====厨房====
    QLabel *kitchenLabel = new QLabel("厨房", this);
    kitchenLabel->setGeometry(320, 20, 60, 30);
    kitchenLabel->setStyleSheet("font-weight: bold; font-size: 16px; color: #333;");
    kitchenLampLabel = new QLabel(this);
    kitchenLampLabel->setPixmap(QPixmap(":/images/off.png"));
    kitchenLampLabel->setMinimumSize(QPixmap(":/images/off.png").size());
    kitchenLampLabel->setGeometry(340 , 60, 50 , 50);
    kitchenLampButton = new QPushButton("开",this);
    kitchenLampButton->setGeometry(340 , 150, 50 , 50);
    connect(kitchenLampButton,&QPushButton::clicked,this,&FurnitureWidget::slot_kitchenLamp);
    isKitchenLamp = false;
    m_kitchenVentilatorLevel = 0;
    QPixmap ventPixmap(":/images/open.png");
    QPixmap ventScaled = ventPixmap.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    kitchenVentilatorLabel = new QLabel(this);
    kitchenVentilatorLabel->setPixmap(ventScaled);
    kitchenVentilatorLabel->setGeometry(485, 60, 50, 50);
    kitchenVentilatorButton = new QPushButton("开",this);
    kitchenVentilatorButton->setGeometry(485 , 150 , 50 , 50);
    connect(kitchenVentilatorButton,&QPushButton::clicked,this,&FurnitureWidget::slot_kitchenVentilator);
    //====书房====
    QLabel *studyRoomLabel = new QLabel("书房", this);
    studyRoomLabel->setGeometry(20, 880 , 60, 30);
    studyRoomLampLabel = new QLabel(this);
    studyRoomLampLabel->setPixmap(QPixmap(":/images/off.png"));
    studyRoomLampLabel->setGeometry(150, 700 , 50 , 50);
    studyRoomLampButton = new QPushButton("开",this);
    studyRoomLampButton->setGeometry(150, 790, 50 , 50);
    connect(studyRoomLampButton,&QPushButton::clicked,this,&FurnitureWidget::slot_studyRoomLamp);
    isStudyRoomLamp = false;
    m_studyRoomAirLevel = 0;
    QPixmap ventPixmap1(":/images/open.png");
    QPixmap ventScaled1 = ventPixmap1.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    studyRoomAirLabel = new QLabel(this);
    studyRoomAirLabel->setPixmap(ventScaled1);
    studyRoomAirLabel->setGeometry(255, 700, 50, 50);
    studyRoomAirButton = new QPushButton("开",this);
    studyRoomAirButton->setGeometry(255, 790, 50 , 50);
    connect(studyRoomAirButton,&QPushButton::clicked,this,&FurnitureWidget::slot_studyRoomAir);
    //====客厅====
    QLabel *livingRoomLabel = new QLabel("客厅", this);
    livingRoomLabel->setGeometry(600 , 880, 60, 30);
    livingRoomLampLabel = new QLabel(this);
    livingRoomLampLabel->setPixmap(QPixmap(":/images/off.png"));
    livingRoomLampLabel->setGeometry(620, 700, 50 , 50);
    livingRoomLampButton = new QPushButton("开",this);
    livingRoomLampButton->setGeometry(620, 790 , 50 , 50);
    connect(livingRoomLampButton,&QPushButton::clicked,this,&FurnitureWidget::slot_livingRoomLamp);
    isLivingRoomLamp = false;
    m_livingRoomAirLevel = 0;
    QPixmap ventPixmap2(":/images/open.png");
    QPixmap ventScaled2 = ventPixmap2.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    livingRoomAirLabel = new QLabel(this);
    livingRoomAirLabel->setPixmap(ventScaled2);
    livingRoomAirLabel->setGeometry(920, 700, 50, 50);
    livingRoomAirButton = new QPushButton("开",this);
    livingRoomAirButton->setGeometry(920, 790, 50 , 50);
    connect(livingRoomAirButton,&QPushButton::clicked,this,&FurnitureWidget::slot_livingRoomAir);
    QLabel *livingRoomTempLabel = new QLabel("温度:", this);
    livingRoomTempLabel->setGeometry(700, 670, 50, 50);
    livingRoomTempEdit = new QLineEdit(this);
    livingRoomTempEdit->setGeometry(700, 710, 170, 50);
    livingRoomTempEdit->setReadOnly(true);
    livingRoomTempEdit->setText("--");
    QLabel *livingRoomHumidityLabel = new QLabel("湿度:", this);
    livingRoomHumidityLabel->setGeometry(700, 750, 50, 50);
    livingRoomHumidityEdit = new QLineEdit(this);
    livingRoomHumidityEdit->setGeometry(700, 790, 170, 50);
    livingRoomHumidityEdit->setReadOnly(true);
    //====餐厅====
    QLabel *diningRoomLabel = new QLabel("餐厅", this);
    diningRoomLabel->setGeometry(600, 20, 60, 30);
    diningRoomLampLabel = new QLabel(this);
    diningRoomLampLabel->setPixmap(QPixmap(":/images/off.png"));
    diningRoomLampLabel->setGeometry(800 , 60 , 50 , 50);
    diningRoomLampButton = new QPushButton("开",this);
    diningRoomLampButton->setGeometry(800 , 150 , 50 , 50);
    connect(diningRoomLampButton,&QPushButton::clicked,this,&FurnitureWidget::slot_diningRoomLamp);
    isDiningRoomLamp = false;
    //====卫生间====
    QLabel *toiletLabel = new QLabel("卫生间", this);
    toiletLabel->setGeometry(1120, 20 , 60, 30);
    toiletLampLabel = new QLabel(this);
    toiletLampLabel->setPixmap(QPixmap(":/images/off.png"));
    toiletLampLabel->setGeometry(1150 , 60 , 50 , 50);
    toiletLampButton = new QPushButton("开",this);
    toiletLampButton->setGeometry(1150 , 150 , 50 , 50);
    connect(toiletLampButton,&QPushButton::clicked,this,&FurnitureWidget::slot_toiletLamp);
    isToiletLamp = false;
    //====次卧====
    QLabel *secondBedroomLabel = new QLabel("次卧", this);
    secondBedroomLabel->setGeometry(1400, 20 , 60, 30);
    secondBedroomLampLabel = new QLabel(this);
    secondBedroomLampLabel->setPixmap(QPixmap(":/images/off.png"));
    secondBedroomLampLabel->setGeometry(1650 , 60 , 50 , 50);
    secondBedroomLampButton = new QPushButton("开",this);
    secondBedroomLampButton->setGeometry(1650 , 150 , 50 , 50);
    connect(secondBedroomLampButton,&QPushButton::clicked,this,&FurnitureWidget::slot_secondBedroomLamp);
    isSecondBedroomLamp = false;
    //====主卧====
    QLabel *masterBedroomLabel = new QLabel("主卧", this);
    masterBedroomLabel->setGeometry(1320, 880 , 60, 30);
    masterBedroomLampLabel = new QLabel(this);
    masterBedroomLampLabel->setPixmap(QPixmap(":/images/off.png"));
    masterBedroomLampLabel->setGeometry(1350 , 700 , 50 , 50);
    masterBedroomLampButton = new QPushButton("开",this);
    masterBedroomLampButton->setGeometry(1350 , 790 , 50 , 50);
    connect(masterBedroomLampButton,&QPushButton::clicked,this,&FurnitureWidget::slot_masterBedroomLamp);
    isMasterBedroomLamp = false;
    m_masterBedroomAirLevel = 0;
    QPixmap ventPixmap3(":/images/open.png");
    QPixmap ventScaled3 = ventPixmap3.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    masterBedroomAirLabel = new QLabel(this);
    masterBedroomAirLabel->setPixmap(ventScaled3);
    masterBedroomAirLabel->setGeometry(1650, 700, 50, 50);
    masterBedroomAirButton = new QPushButton("开",this);
    masterBedroomAirButton->setGeometry(1650, 790, 50 , 50);
    connect(masterBedroomAirButton,&QPushButton::clicked,this,&FurnitureWidget::slot_masterBedroomAir);
    QLabel *masterRoomTempLabel = new QLabel("温度:", this);
    masterRoomTempLabel->setGeometry(1430, 670, 50, 50);
    masterRoomTempEdit = new QLineEdit(this);
    masterRoomTempEdit->setGeometry(1430, 710, 170, 50);
    masterRoomTempEdit->setReadOnly(true);
    QLabel *masterRoomHumidityLabel = new QLabel("湿度:", this);
    masterRoomHumidityLabel->setGeometry(1430, 750, 50, 50);
    masterRoomHumidityEdit = new QLineEdit(this);
    masterRoomHumidityEdit->setGeometry(1430, 790, 170, 50);
    masterRoomHumidityEdit->setReadOnly(true);
}
FurnitureWidget::~FurnitureWidget(){}
void FurnitureWidget::paintEvent(QPaintEvent *event){
    double curWidth = this->width();
    double curHeight = this->height();
    QPainter painter(this);
    QPen pen(Qt::blue);
    pen.setWidth(8);
    painter.setPen(pen);
    painter.drawRect(0,0,curWidth,curHeight);
    pen.setColor(Qt::black);
    pen.setWidth(4);
    painter.setPen(pen);
    painter.drawLine(300, 0, 300, 340);
    painter.drawLine(300, 540, 300, 600);
    painter.drawLine(0, 600, 490, 600);
    painter.drawLine(550, 600, 580, 600);
    painter.drawLine(580, 600, 580, 1000);
    painter.drawLine(300, 300, 580, 300);
    painter.drawLine(580, 0, 580, 50);
    painter.drawLine(580, 240, 580, 300);
    painter.drawLine(1100, 0, 1100, 300);
    painter.drawLine(1100, 300, 1300, 300);
    painter.drawLine(1340, 300, 1420, 300);
    painter.drawLine(1380, 300, 1380, 0);
    painter.drawLine(1460, 300, 1500, 300);
    painter.drawLine(1500, 300, 1500, 600);
    painter.drawLine(1500, 450, 1800, 450);
    painter.drawLine(1480, 600, 1500, 600);
    painter.drawLine(1300, 600, 1420, 600);
    painter.drawLine(1300, 600, 1300, 1000);
}
//========厨房灯========
void FurnitureWidget::slot_kitchenLamp(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    int cmd = isKitchenLamp ? Common::kitchenLampClose : Common::kitchenLampOpen;
    fuTcpServer->sendCommand(cmd);
    isKitchenLamp = !isKitchenLamp;
    kitchenLampAfter();
}
void FurnitureWidget::kitchenLampAfter(){
    kitchenLampLabel->setPixmap(isKitchenLamp ? QPixmap(":/images/on.png") : QPixmap(":/images/off.png"));
    kitchenLampButton->setText(isKitchenLamp ? "关" : "开");
}
//========油烟机========
void FurnitureWidget::slot_kitchenVentilator(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    m_kitchenVentilatorLevel++;
    if(m_kitchenVentilatorLevel>2) m_kitchenVentilatorLevel=0;
    int cmd;
    switch(m_kitchenVentilatorLevel){
    case 0:cmd=Common::kitchenVentilatorClose;break;
    case 1:cmd=Common::kitchenVentilatorOpen;break;
    case 2:cmd=Common::kitchenVentilatorChange;break;
    default:cmd=Common::kitchenVentilatorClose;
    }
    fuTcpServer->sendCommand(cmd);
    kitchenVentilatorAfter();
}
void FurnitureWidget::kitchenVentilatorAfter(){
    QPixmap pix;
    switch(m_kitchenVentilatorLevel){
    case 0:pix.load(":/images/open.png");kitchenVentilatorButton->setText("开");break;
    case 1:pix.load(":/images/didang.png");kitchenVentilatorButton->setText("换");break;
    case 2:pix.load(":/images/gaodang.png");kitchenVentilatorButton->setText("关");break;
    }
    kitchenVentilatorLabel->setPixmap(pix.scaled(50,50,Qt::KeepAspectRatio));
}
//========餐厅灯========
void FurnitureWidget::slot_diningRoomLamp(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    int cmd = isDiningRoomLamp ? Common::diningRoomLampClose : Common::diningRoomLampOpen;
    fuTcpServer->sendCommand(cmd);
    isDiningRoomLamp = !isDiningRoomLamp;
    diningRoomLampAfter();
}
void FurnitureWidget::diningRoomLampAfter(){
    diningRoomLampLabel->setPixmap(isDiningRoomLamp ? QPixmap(":/images/on.png") : QPixmap(":/images/off.png"));
    diningRoomLampButton->setText(isDiningRoomLamp ? "关" : "开");
}
//========卫生间灯========
void FurnitureWidget::slot_toiletLamp(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    int cmd = isToiletLamp ? Common::toiletLampClose : Common::toiletLampOpen;
    fuTcpServer->sendCommand(cmd);
    isToiletLamp = !isToiletLamp;
    toiletLampAfter();
}
void FurnitureWidget::toiletLampAfter(){
    toiletLampLabel->setPixmap(isToiletLamp ? QPixmap(":/images/on.png") : QPixmap(":/images/off.png"));
    toiletLampButton->setText(isToiletLamp ? "关" : "开");
}
//========次卧灯========
void FurnitureWidget::slot_secondBedroomLamp(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
int cmd = isSecondBedroomLamp ? Common::secondBedroomLampClose : Common::secondBedroomLampOpen;
     fuTcpServer->sendCommand(cmd);
    isSecondBedroomLamp = !isSecondBedroomLamp;
    secondBedroomLampAfter();
}
void FurnitureWidget::secondBedroomLampAfter(){
    secondBedroomLampLabel->setPixmap(isSecondBedroomLamp ? QPixmap(":/images/on.png") : QPixmap(":/images/off.png"));
    secondBedroomLampButton->setText(isSecondBedroomLamp ? "关" : "开");
}
//========书房灯========
void FurnitureWidget::slot_studyRoomLamp(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    int cmd = isStudyRoomLamp ? Common::studyRoomLampClose : Common::studyRoomLampOpen;
    fuTcpServer->sendCommand(cmd);
    isStudyRoomLamp = !isStudyRoomLamp;
    studyRoomLampAfter();
}
void FurnitureWidget::studyRoomLampAfter(){
    studyRoomLampLabel->setPixmap(isStudyRoomLamp ? QPixmap(":/images/on.png") : QPixmap(":/images/off.png"));
    studyRoomLampButton->setText(isStudyRoomLamp ? "关" : "开");
}
//========书房空调========
void FurnitureWidget::slot_studyRoomAir(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    m_studyRoomAirLevel++;
    if(m_studyRoomAirLevel>2) m_studyRoomAirLevel=0;
    int cmd;
    switch(m_studyRoomAirLevel){
    case 0:cmd=Common::studyRoomAirClose;break;
    case 1:cmd=Common::studyRoomAirOpen;break;
    case 2:cmd=Common::studyRoomAirChange;break;
    default:cmd=Common::studyRoomAirClose;
    }
    fuTcpServer->sendCommand(cmd);
    studyRoomAirAfter();
}
void FurnitureWidget::studyRoomAirAfter(){
    QPixmap pix;
    switch(m_studyRoomAirLevel){
    case 0:pix.load(":/images/open.png");studyRoomAirButton->setText("开");break;
    case 1:pix.load(":/images/choufeng.png");studyRoomAirButton->setText("换");break;
    case 2:pix.load(":/images/chushi.png");studyRoomAirButton->setText("关");break;
    }
    studyRoomAirLabel->setPixmap(pix.scaled(50,50,Qt::KeepAspectRatio));
}
//========客厅灯========
void FurnitureWidget::slot_livingRoomLamp(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    int cmd = isLivingRoomLamp ? Common::livingRoomLampClose : Common::livingRoomLampOpen;
    fuTcpServer->sendCommand(cmd);
    isLivingRoomLamp = !isLivingRoomLamp;
    livingRoomLampAfter();
}
void FurnitureWidget::livingRoomLampAfter(){
    livingRoomLampLabel->setPixmap(isLivingRoomLamp ? QPixmap(":/images/on.png") : QPixmap(":/images/off.png"));
    livingRoomLampButton->setText(isLivingRoomLamp ? "关" : "开");
}
//========客厅空调========
void FurnitureWidget::slot_livingRoomAir(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    m_livingRoomAirLevel++;
    if(m_livingRoomAirLevel>2) m_livingRoomAirLevel=0;
    int cmd;
    switch(m_livingRoomAirLevel){
    case 0:cmd=Common::livingRoomAirClose;break;
    case 1:cmd=Common::livingRoomAirOpen;break;
    case 2:cmd=Common::livingRoomAirChange;break;
    default:cmd=Common::livingRoomAirClose;
    }
    fuTcpServer->sendCommand(cmd);
    livingRoomAirAfter();
}
void FurnitureWidget::livingRoomAirAfter(){
    QPixmap pix;
    switch(m_livingRoomAirLevel){
    case 0:pix.load(":/images/open.png");livingRoomAirButton->setText("开");break;
    case 1:pix.load(":/images/choufeng.png");livingRoomAirButton->setText("换");break;
    case 2:pix.load(":/images/chushi.png");livingRoomAirButton->setText("关");break;
    }
    livingRoomAirLabel->setPixmap(pix.scaled(50,50,Qt::KeepAspectRatio));
}
//========主卧灯========
void FurnitureWidget::slot_masterBedroomLamp(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    int cmd = isMasterBedroomLamp ? Common::masterBedroomLampClose : Common::masterBedroomLampOpen;
    fuTcpServer->sendCommand(cmd);
    isMasterBedroomLamp = !isMasterBedroomLamp;
    masterBedroomLampAfter();
}
void FurnitureWidget::masterBedroomLampAfter(){
    masterBedroomLampLabel->setPixmap(isMasterBedroomLamp ? QPixmap(":/images/on.png") : QPixmap(":/images/off.png"));
    masterBedroomLampButton->setText(isMasterBedroomLamp ? "关" : "开");
}
//========主卧空调========
void FurnitureWidget::slot_masterBedroomAir(){
    if(fuTcpServer->socket==nullptr){
        QMessageBox::information(this,"提示","客户端未连接");
        return;
    }
    m_masterBedroomAirLevel++;
    if(m_masterBedroomAirLevel>2) m_masterBedroomAirLevel=0;
    int cmd;
    switch(m_masterBedroomAirLevel){
    case 0:cmd=Common::masterBedAirClose;break;
    case 1:cmd=Common::masterBedAirOpen;break;
    case 2:cmd=Common::masterBedAirChange;break;
    default:cmd=Common::masterBedAirClose;
    }
    fuTcpServer->sendCommand(cmd);
    masterBedroomAirAfter();
}
void FurnitureWidget::masterBedroomAirAfter(){
    QPixmap pix;
    switch(m_masterBedroomAirLevel){
    case 0:pix.load(":/images/open.png");masterBedroomAirButton->setText("开");break;
    case 1:pix.load(":/images/choufeng.png");masterBedroomAirButton->setText("换");break;
    case 2:pix.load(":/images/chushi.png");masterBedroomAirButton->setText("关");break;
    }
    masterBedroomAirLabel->setPixmap(pix.scaled(50,50,Qt::KeepAspectRatio));
}
//========温湿度查询========
void FurnitureWidget::slot_livingRoomTemp()
{
    if (!fuTcpServer->socket || fuTcpServer->socket->state() != QTcpSocket::ConnectedState)
    {
        QMessageBox::information(this, "提示", "下位机未连接");
        return;
    }
    fuTcpServer->sendCommand(Common::livingRoomTemp);
}

void FurnitureWidget::slot_livingRoomHumidity()
{
    if (!fuTcpServer->socket || fuTcpServer->socket->state() != QTcpSocket::ConnectedState)
    {
        QMessageBox::information(this, "提示", "下位机未连接");
        return;
    }
    fuTcpServer->sendCommand(Common::livingRoomHumidity);
}

void FurnitureWidget::slot_masterRoomTemp()
{
    if (!fuTcpServer->socket || fuTcpServer->socket->state() != QTcpSocket::ConnectedState)
    {
        QMessageBox::information(this, "提示", "下位机未连接");
        return;
    }
    fuTcpServer->sendCommand(Common::masterRoomTemp);
}

void FurnitureWidget::slot_masterRoomHumidity()
{
    if (!fuTcpServer->socket || fuTcpServer->socket->state() != QTcpSocket::ConnectedState)
    {
        QMessageBox::information(this, "提示", "下位机未连接");
        return;
    }
    fuTcpServer->sendCommand(Common::masterRoomHumidity);
}
