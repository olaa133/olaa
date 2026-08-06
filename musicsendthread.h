#ifndef MUSICSENDTHREAD_H
#define MUSICSENDTHREAD_H

#include <QObject>
#include <QThread>
#include <QFile>
#include <QTcpSocket>
#include <QDebug>

class MusicSendThread : public QThread
{
    Q_OBJECT
public:
    explicit MusicSendThread(QTcpSocket *socket, QString filePath, QObject *parent = 0);

    void setStop(bool isStop) {
        this->isStop = isStop;
    }

    bool getStop() {
        return this->isStop;
    }

protected:
    void run() override;

private:
    QString filePath;
    QTcpSocket *socket;
    bool isStop = false;
};

#endif // MUSICSENDTHREAD_H
