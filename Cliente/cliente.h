#ifndef CLIENTE_H
#define CLIENTE_H

#include <QWidget>
#include <QTcpSocket>
QT_BEGIN_NAMESPACE
namespace Ui {
class Cliente;
}
QT_END_NAMESPACE

class Cliente : public QWidget
{
    Q_OBJECT

public:
    Cliente(QWidget *parent = nullptr);
    ~Cliente();

private:
    Ui::Cliente *ui;
    // socket
    QTcpSocket *clientSocket = nullptr;
    // Flujo de datos recibidos
    QDataStream in;
private slots:
    //solicitar conexion
    void requestMessage();
    // leer el mensaje
    void readMessage();
};
#endif // CLIENTE_H
