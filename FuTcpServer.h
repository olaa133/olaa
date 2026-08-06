#ifndef FUTCPSERVER_H
#define FUTCPSERVER_H
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QMessageBox>
#include <QTimer>
#include <QQueue>
class FurnitureWidget;
class FuTcpServer : public QObject
{
    Q_OBJECT
private:
    explicit FuTcpServer(QObject *parent = nullptr);
    // 静态单例指针
    static FuTcpServer *fuTcpServer;
public:
    QString ip= "192.168.43.92";
    int port = 10000;
    int command = 0;
    QQueue<int> cmdQueue;
    bool sending = false;
    QTcpSocket *socket = nullptr;
    QTcpServer *server = nullptr;
    QString curQueryRoom;
    FurnitureWidget *m_furnitureWidget = nullptr;
    // 获取单例，保证一定会创建实例
    static FuTcpServer* getTcpServer();
    void initServer();
    void setFurnitureWidget(FurnitureWidget *widget);
    void startTimer();
    void sendCommand(int cmd);
    void flush();
    void notifyReplyReceived();
    void syncUiByCmd(int cmd);
signals:
    void signal_readData();
public slots:
    void slot_newConnection();
    void slot_closeConnection();
    void slot_readData();
    void slot_sendTempHumidity();
private:
    QTimer *m_timer = nullptr;
    int m_sendIndex = 0;
};
#endif
