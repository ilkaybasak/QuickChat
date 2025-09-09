#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , socket(new QTcpSocket(this))
{
    ui->setupUi(this);

    ui->btnConnect->setStyleSheet(
        "color:white;"
        "background-color: #822d22;"

        );
    ui->btnSend->setStyleSheet(
        "color:white;"
        "background-color: #822d22;"

        );






    //baglan butonu
    connect(ui->btnConnect,&QPushButton::clicked,this, &MainWindow::toggleConnection);

    //gönder butonu
    connect(ui->btnSend,&QPushButton::clicked,this,&MainWindow::sendMessage);

    //serverdan mesaj gelirse
    connect(socket, &QTcpSocket::readyRead,this,&MainWindow::readData);

    connect(socket,&QTcpSocket::connected, [=](){
        ui->textEdit->append("Server'a Bağlandı!");
        ui->btnConnect->setText("Bağlantıyı kes");

    });

    connect(socket,&QTcpSocket::disconnected, [=](){
        ui->textEdit->append("Bağlanti koptu!");
        ui->btnConnect->setText("Server'a Bağlan!");
    });




    ui->btnConnect->setText("Server'a Bağlan!");

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::toggleConnection(){
    if(socket->state()== QAbstractSocket::ConnectedState){
        socket->disconnectFromHost();
        ui->textEdit->append("Server bağlantisi kapatıldı!");

    }else{
        QString ip = ui->lineEditIP->text();
        quint16 port = ui->lineEditPort->text().toUShort();
        if(ip.isEmpty() || port == 0){
            ui->textEdit->append("ip veya port gecerli degil");
            return;

        }
        socket->connectToHost(ip,port);
        ui->textEdit->append("Server'a baglaniyor...");

    }

}


void MainWindow::sendMessage(){
    QString msg = ui->lineEdit->text();

    if (msg.isEmpty()){
        return;
        }
    if(socket->state() != QAbstractSocket::ConnectedState){
                ui->textEdit->append("Mesaj gönderilemedi, server'a baglı degil");
                return;
            }
    if(socket->isOpen() && socket->isWritable()){
        socket->write(msg.toUtf8());
        socket->flush();
        ui->textEdit->append("ben: "+msg);
        ui->lineEdit->clear();
    }else{
        ui->textEdit->append("mesaj gönderilemedi, socket yazılabilir durumda değil");
    }




}

void MainWindow::readData(){
    QByteArray data = socket->readAll();
    ui->textEdit->append("server: "+ QString(data));
}



















