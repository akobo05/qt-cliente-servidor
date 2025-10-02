#include "cliente.h"
#include "ui_cliente.h"

Cliente::Cliente(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Cliente)
{
    ui->setupUi(this);
    // Inicializar el socket
    clientSocket =new QTcpSocket(this);
    // Establecer el dispositivo de entrada
    in.setDevice(clientSocket);
    // conexiones
    // cerrar ventana
    connect(ui->pbClose, &QAbstractButton::clicked,this, &QWidget::close);
    // conexion al servidor
    connect(ui->pbConnect, &QAbstractButton::clicked, this, &Cliente::requestMessage);
    // Lectura del mensaje
    connect(clientSocket, &QAbstractSocket::readyRead,this, &Cliente::readMessage);
}

Cliente::~Cliente()
{
    delete ui;
}
void Cliente::requestMessage()
{
    qDebug() <<"requestMessage()";
    QString ipAddress = ui->leIP->text();
    QString port =ui ->lePort->text();
    qDebug() << "IP: " + ipAddress +", puerto: "+port;
    clientSocket->connectToHost(ipAddress,port.toInt());
}
void Cliente::readMessage()
{
    // Configuracion de la transaccion
    in.startTransaction();
    QString msg;
    // configuramos el objeto que recibe el flujo
    in >> msg;
    if (!in.commitTransaction()){
        qDebug()<< "Error en el flujo de datos recibido";
        return;
    }
    qDebug()<< "mensaje: " + msg;
    ui->lblMessage->setText(msg);
}
