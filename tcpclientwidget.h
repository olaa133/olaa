#ifndef TCPCLIENTWIDGET_H
#define TCPCLIENTWIDGET_H
#include <QWidget>
#include <QTcpSocket>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDialog>
#include <QCloseEvent>
#include "common.h"
class TcpClientWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TcpClientWidget(QWidget *parent = nullptr);
private:
    void initUI();
    QTcpSocket m_socket;
    QLineEdit *m_editIp;
    QLineEdit *m_editPort;
    QPushButton *m_btnConnect;
    QPushButton *m_btnDisconnect;
    QPushButton *m_btnSendOk;
    QPushButton *m_btnSendTempHum;
    QTextEdit *m_logEdit;

    // 新增常驻自定义指令控件
    QLineEdit *m_editCustomCmd;
    QPushButton *m_btnSendCustom;

private slots:
    void slotConnect();
    void slotDisconnect();
    void slotReadyRead();
    void slotSendSuccess();
    void slotUploadTempHum();
    void slotConnected();
    void slotDisconnected();
    // 替换弹窗函数，改为常驻发送槽
    void slotSendCustomCmd();
};
#endif // TCPCLIENTWIDGET_H
