#ifndef SERVIDOR_H
#define SERVIDOR_H

#include <QWidget>
#include <QTcpServer>
#include <QTcpSocket>
#include <QRandomGenerator>     //Funcionalidad para aleteoridad
#include <QNetworkInterface>    // Funcionalidad para IPs

QT_BEGIN_NAMESPACE
namespace Ui {
class Servidor;
}
QT_END_NAMESPACE

class Servidor : public QWidget
{
    Q_OBJECT

public:
    Servidor(QWidget *parent = nullptr);
    ~Servidor();

private:
    Ui::Servidor *ui;
    // socket servidor
    QTcpServer *serverSocket =nullptr;
    //contenedor de mensajes
    QVector<QString> randomMessages;
    //Inicializar el servidor
    void initServer();
private slots:
    void sendRandomMessage();

};
#endif // SERVIDOR_H
