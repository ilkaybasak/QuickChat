#include "mainwindow.h" //projenin kendi header dosyasi
#include "ui_mainwindow.h" //ui dosyasının otomatik ürettiği c++ kodu.Nesnelere erişimi saglar.
#include "QDebug" //konsola debug cıktısı almak için

// constructor
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) //initializer list
    , ui(new Ui::MainWindow) //ui nesnesi olusturur
    ,server(new QTcpServer(this)) // QTcpServer nesnesi olusturur. this ile mainwindow nesnenin sahibi oluyor
    , clientSocket(nullptr) //baslangicta client yok
{
    ui->setupUi(this);

    ui->btnStart->setStyleSheet(
        "color: white;"
        "background-color: #822d22;"


        );


    ui->btnSend->setStyleSheet(
        "color: white;"
        "background-color: #822d22;"


        );




    //signal slot mekanizmasi
    //butona basinca start server fonk calisacak
    connect(ui->btnStart,&QPushButton::clicked,this,&MainWindow::toggleServer); // connect(buton,signal,this(baglanti kime),slot(tetiklenecek fonk.))

    //yeni baglanti gelince:
    connect(server,&QTcpServer::newConnection,this,&MainWindow::newConnection); //connect(server nesnesi,signal(client baglaninca tetiklenir),this,slot)

    // mesaj gönder
    connect(ui->btnSend,&QPushButton::clicked,this,&MainWindow::sendMessage);
}

//destructor
MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::newConnection(){
    clientSocket = server->nextPendingConnection();
    ui->textEdit->append("Yeni client bağlandı!");
    connect(clientSocket, &QTcpSocket::readyRead, this,&MainWindow::readData);
}

void MainWindow::readData(){
    QByteArray data = clientSocket->readAll(); //QByteArray qtde binary/text veriler için kullanılan sınıf (clientten gelen tüm veriyi alır)
    ui->textEdit->append("Client: " + QString(data)); //byte veriyi stringe cevirir
}


void MainWindow::sendMessage(){
    if(clientSocket && clientSocket->state() == QAbstractSocket::ConnectedState){
        QString msg = ui->lineEdit->text();
        if(!msg.isEmpty()){
            clientSocket->write(msg.toUtf8());
            ui->textEdit->append("Ben (server): " + msg);
            ui->lineEdit->clear();
        }

    }

}


void  MainWindow::toggleServer(){
    if (server->isListening()){
        server->close();

        if(clientSocket->state() == QAbstractSocket::ConnectedState){
            clientSocket->disconnectFromHost();
            if(clientSocket->state() != QAbstractSocket::UnconnectedState){
                clientSocket->waitForDisconnected(3000);
            }
            clientSocket->deleteLater();
        }




        ui->textEdit->append("Server Durduruldu!");
        ui->btnStart->setText("Server Başlat");

    }else{
        if (server->listen(QHostAddress ::Any,1234)){
            ui->textEdit->append("Server Başlatıldı, Port:1234");
            ui->btnStart->setText("Server Kapat");
        }else{
            ui->textEdit->append("Server başlatılamadı!"+server->errorString());
        }
    }

}























