#include "servidor.h"
#include "ui_servidor.h"

Servidor::Servidor(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Servidor)
{
    ui->setupUi(this);
    // inicializar el server socket
    serverSocket = new QTcpServer(this);
    // inicializar el servidor
    initServer();
    // conexiones
    // cerrar ventana
    connect(ui->pbClose, &QAbstractButton::clicked,this, &QWidget::close);
    // enciar un mensaje aleatorio ante una solicitud de conexion
    connect(serverSocket,&QTcpServer::newConnection,this, &Servidor::sendRandomMessage);
}

Servidor::~Servidor()
{
    delete ui;
}

void Servidor::initServer()
{
//crear mensjaes aleatorio
    for (int i=0;i<100;++i){
    randomMessages << "Mensaje aleatorio "+ QString::number(i);
    }
    // Arrancar el socket server
    if(!serverSocket->listen()){
        qDebug()<<"Error en el servidor" + serverSocket->errorString();
        return;
    }
    // obtener el puerto
    QString port= QString::number(serverSocket->serverPort());
    // obetener el IP
    QString IP;
    //Lista de IPs posibles
    QList<QHostAddress> ipList =QNetworkInterface::allAddresses();
    for (int i =0;i<ipList.size();++i){
        if((ipList.at(i) != QHostAddress::LocalHost) && ipList.at(i).toIPv4Address()){
            IP = ipList.at(i).toString();
            break;
        }

    }
    // Publicamos la informacion
    QString info = "IP: " +IP + ", puerto: "+ port;
    ui->lblIPPort->setText(info);
}

void Servidor::sendRandomMessage()
{
    // Seleccionar el mensaje aletorio
    QString rndMessage = randomMessages[QRandomGenerator::global()->bounded(randomMessages.size())];
    // imprimir mensaje
    ui->lblRndMessage->setText(rndMessage);
    //medio
    QByteArray qByteArray;
    //canal
    QDataStream qDataStream(&qByteArray,QIODevice::WriteOnly);
    // insertar el mensaje en el canal
    qDataStream << rndMessage;
    // creamos un nuevo socket cliente local para antender el pedido del cliente remoto
    QTcpSocket *clientConnection = serverSocket->nextPendingConnection();
    // cuando el cliente termina su trabajo se elimina el socket
    connect(clientConnection, &QAbstractSocket::disconnected, clientConnection, &QObject::deleteLater);
    //enviar el mensaje al medio
    clientConnection->write(qByteArray);
    // termina el envio de datos, el socket se desconecta
    clientConnection->disconnectFromHost();
}
