#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDateTime>
#include <QString>

CUdpServer *p_UdpServer = nullptr;
QByteArray ba_RX;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    p_UdpServer = new CUdpServer();
    p_UdpServer->SetDestIP("192.168.0.100");
    p_UdpServer->SetBindIPandPort("192.168.0.2", 1234);
    connect(p_UdpServer,SIGNAL(SignalData(QByteArray&)),this,SLOT(GetDatagram(QByteArray&)));
}

MainWindow::~MainWindow()
{
    delete p_UdpServer;
    delete ui;
}


void MainWindow::on_pushButton_clicked()
{
    QByteArray ba_data = "/time\r\n";
    p_UdpServer->writeDatagram(ba_data, 1234);
}

void MainWindow::GetDatagram(QByteArray &datagram)
{
    qDebug() << datagram;
    ba_RX=datagram;
    QString string = QString::fromUtf8(ba_RX);
    ui->label->setText("Текущее время: "+ string);
}

QString getCurrentDateTimeString()
{
    QDateTime current = QDateTime::currentDateTime();
    return current.toString("yyyy-MM-dd HH:mm:ss") + "\r\n";
}

void MainWindow::on_pushButton_2_clicked()
{
    QString CurrentDateTimeString = getCurrentDateTimeString();
    QByteArray ba_data = CurrentDateTimeString.toUtf8();
    p_UdpServer->writeDatagram(ba_data, 1234);
}
