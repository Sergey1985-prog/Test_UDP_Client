#include "udpserver.h"
#include <QDebug>

CUdpServer::CUdpServer(QObject *parent) : QObject(parent)
{
    socket = new QUdpSocket(this);
    BindPort = 5060;        // по умолчанию
    DestIP = "192.168.1.10";// по умолчанию
    DestPort = 5000;        // по умолчанию
    connect(socket, &QUdpSocket::readyRead, this, &CUdpServer::processPendingDatagrams);

}

void CUdpServer::processPendingDatagrams()
{
    while (socket->hasPendingDatagrams())
    {
        QByteArray datagram;
        datagram.resize(socket->pendingDatagramSize());
        QHostAddress sender;
        quint16 senderPort;
        socket->readDatagram(datagram.data(), datagram.size(), &sender, &senderPort);
        SignalData(datagram);
    }
}

void CUdpServer::writeDatagram(QByteArray &data, quint16 port)
{
    socket->writeDatagram(data, QHostAddress(DestIP), port);
}

void CUdpServer::writeDatagram(QByteArray &data)
{
   socket->writeDatagram(data, QHostAddress(DestIP), this->DestPort);
}

void CUdpServer::SetDestIP(QString DestIP)
{
    this->DestIP = DestIP;
}

QString CUdpServer::GetDestIP()
{
    return this->DestIP;
}

void CUdpServer::SetPortIP(quint16 DestPort)
{
    this->DestPort = DestPort;
}

quint16 CUdpServer::GetPortIP()
{
    return this->DestPort;
}

void CUdpServer::SetBindIPandPort(QString IP, quint16 BindPort)
{
    this->BindPort = BindPort;
    socket->bind(QHostAddress(IP), BindPort);
}
