#include "MusicSendThread.h"

MusicSendThread::MusicSendThread(QTcpSocket *socket, QString filePath, QObject *parent)
    : QThread(parent)
    , socket(socket)
    , filePath(filePath)
{
}

void MusicSendThread::run()
{
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "无法打开音频文件:" << filePath;
        return;
    }

    while (!isStop && !file.atEnd()) {
        QByteArray data = file.read(1024);
        if (!data.isEmpty()) {
            if (socket && socket->state() == QTcpSocket::ConnectedState) {
                socket->write(data);
                socket->flush();
            }
        }
        msleep(10);
    }

    file.close();
    qDebug() << "音乐发送线程结束";
}
