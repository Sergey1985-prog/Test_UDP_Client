#ifndef UDPSERVER_H
#define UDPSERVER_H

#include <QObject>
#include <QUdpSocket>
#include <QFile>
#include <QDir>
class CUdpServer : public QObject
{
    Q_OBJECT
public:
    explicit CUdpServer(QObject *parent = nullptr);
    void writeDatagram(QByteArray &data);
    void writeDatagram(QByteArray &data, quint16 port);
    void SetDestIP(QString DestIP);
    QString GetDestIP();
    void SetPortIP(quint16 DestPort);
    quint16 GetPortIP();
    void SetBindIPandPort(QString IP, quint16 BindPort);
    void SaveInFile(bool value, QString nameFile="");
signals:
    void SignalData(QByteArray &data);
private slots:
    void processPendingDatagrams();
private:
    QUdpSocket *socket;
    QString DestIP;
    quint16 DestPort;
    quint16 BindPort;
};

#endif // UDPSERVER_H
