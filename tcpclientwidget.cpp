#include "tcpclientwidget.h"
#include <QMessageBox>
#include <QDateTime>
TcpClientWidget::TcpClientWidget(QWidget *parent)
    : QWidget(parent)
{
    initUI();
    // 信号绑定，全部使用 m_socket.xxx
    connect(&m_socket, &QTcpSocket::readyRead, this, &TcpClientWidget::slotReadyRead);
    connect(&m_socket, &QTcpSocket::connected, this, &TcpClientWidget::slotConnected);
    connect(&m_socket, &QTcpSocket::disconnected, this, &TcpClientWidget::slotDisconnected);
}
void TcpClientWidget::initUI()
{
    this->setWindowTitle("模拟下位机客户端");
    this->resize(650, 450);
    QHBoxLayout *ipLayout = new QHBoxLayout;
    ipLayout->addWidget(new QLabel("服务端IP："));
    m_editIp = new QLineEdit("192.168.43.92");
    ipLayout->addWidget(m_editIp);
    ipLayout->addWidget(new QLabel("端口："));
    m_editPort = new QLineEdit("10000");
    ipLayout->addWidget(m_editPort);

    QHBoxLayout *btnLayout1 = new QHBoxLayout;
    m_btnConnect = new QPushButton("连接服务端");
    m_btnDisconnect = new QPushButton("断开连接");
    m_btnDisconnect->setEnabled(false);
    btnLayout1->addWidget(m_btnConnect);
    btnLayout1->addWidget(m_btnDisconnect);

    QHBoxLayout *btnLayout2 = new QHBoxLayout;
    m_btnSendOk = new QPushButton("发送执行成功(1)");
    m_btnSendTempHum = new QPushButton("上报温湿度数据");
    m_btnSendOk->setEnabled(false);
    m_btnSendTempHum->setEnabled(false);
    btnLayout2->addWidget(m_btnSendOk);
    btnLayout2->addWidget(m_btnSendTempHum);

    // ====== 新增常驻自定义指令输入行 ======
    QHBoxLayout *customCmdLayout = new QHBoxLayout;
    customCmdLayout->addWidget(new QLabel("自定义指令："));
    m_editCustomCmd = new QLineEdit;
    m_editCustomCmd->setPlaceholderText("输入要发送的TCP指令，回车/点发送均可");
    m_btnSendCustom = new QPushButton("发送指令");
    // 初始不可用
    m_editCustomCmd->setEnabled(false);
    m_btnSendCustom->setEnabled(false);
    customCmdLayout->addWidget(m_editCustomCmd);
    customCmdLayout->addWidget(m_btnSendCustom);

    m_logEdit = new QTextEdit;
    m_logEdit->setReadOnly(true);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(8);
    mainLayout->addLayout(ipLayout);
    mainLayout->addLayout(btnLayout1);
    mainLayout->addLayout(btnLayout2);
    mainLayout->addLayout(customCmdLayout); // 自定义指令行加入布局
    mainLayout->addWidget(m_logEdit);

    // 按钮信号绑定
    connect(m_btnConnect, &QPushButton::clicked, this, &TcpClientWidget::slotConnect);
    connect(m_btnDisconnect, &QPushButton::clicked, this, &TcpClientWidget::slotDisconnect);
    connect(m_btnSendOk, &QPushButton::clicked, this, &TcpClientWidget::slotSendSuccess);
    connect(m_btnSendTempHum, &QPushButton::clicked, this, &TcpClientWidget::slotUploadTempHum);
    // 常驻自定义发送按钮绑定
    connect(m_btnSendCustom, &QPushButton::clicked, this, &TcpClientWidget::slotSendCustomCmd);
    // 输入框按回车直接发送，更方便
    connect(m_editCustomCmd, &QLineEdit::returnPressed, this, &TcpClientWidget::slotSendCustomCmd);
}
void TcpClientWidget::slotConnect()
{
    QString ip = m_editIp->text().trimmed();
    int port = m_editPort->text().toInt();
    if(ip.isEmpty() || port <= 0)
    {
        QMessageBox::warning(this, "提示", "IP或端口非法");
        return;
    }
    m_socket.connectToHost(ip, port);
    m_logEdit->append(QString("[%1] 正在连接 %2:%3")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss"))
        .arg(ip).arg(port));
}
void TcpClientWidget::slotDisconnect()
{
    if(m_socket.state() == QTcpSocket::ConnectedState)
        m_socket.disconnectFromHost();
}
void TcpClientWidget::slotConnected()
{
    m_logEdit->append(QString("[%1] 连接服务端成功！")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss")));
    m_btnConnect->setEnabled(false);
    m_btnDisconnect->setEnabled(true);
    m_btnSendOk->setEnabled(true);
    m_btnSendTempHum->setEnabled(true);
    // 启用自定义指令输入框与发送按钮
    m_editCustomCmd->setEnabled(true);
    m_btnSendCustom->setEnabled(true);
}
void TcpClientWidget::slotDisconnected()
{
    m_logEdit->append(QString("[%1] 与服务端断开连接")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss")));
    m_btnConnect->setEnabled(true);
    m_btnDisconnect->setEnabled(false);
    m_btnSendOk->setEnabled(false);
    m_btnSendTempHum->setEnabled(false);
    // 断开后禁用自定义输入区域
    m_editCustomCmd->setEnabled(false);
    m_btnSendCustom->setEnabled(false);
}
void TcpClientWidget::slotReadyRead()
{
    QByteArray data = m_socket.readAll();
    QString cmd = QString::fromUtf8(data).trimmed();
    m_logEdit->append(QString("[%1] 收到服务端指令：%2")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss")).arg(cmd));
}
void TcpClientWidget::slotSendSuccess()
{
    if(m_socket.state() != QTcpSocket::ConnectedState) return;
    m_socket.write("1");
    m_logEdit->append(QString("[%1] 发送回执：1")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss")));
}
void TcpClientWidget::slotUploadTempHum()
{
    if(m_socket.state()!=QTcpSocket::ConnectedState) return;
    // 每条独立发送，带换行防止粘包
    m_socket.write("26-301\n");
    m_socket.write("45-302\n");
    m_socket.write("24-303\n");
    m_socket.write("40-304\n");
    m_logEdit->append(QString("[%1]上报温湿度").arg(QDateTime::currentDateTime().toString("HH:mm:ss")));
}
// 常驻自定义指令发送逻辑，替代弹窗
void TcpClientWidget::slotSendCustomCmd()
{
    if(m_socket.state() != QTcpSocket::ConnectedState)
    {
        m_logEdit->append("【警告】未连接服务端，无法发送指令");
        return;
    }
    QString cmdText = m_editCustomCmd->text().trimmed();
    if(cmdText.isEmpty())
    {
        m_logEdit->append("【提示】自定义指令不能为空");
        return;
    }
    m_socket.write(cmdText.toUtf8());
    m_logEdit->append(QString("[%1] 手动发送指令：%2")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss"))
        .arg(cmdText));
    // 可选：发送后清空输入框
    // m_editCustomCmd->clear();
}
