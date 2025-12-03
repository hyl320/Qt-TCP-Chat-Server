#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QTcpServer>
#include "mycombobox.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    QTcpServer *server;
    int currentclientIndex;
public slots:
    void onnewClientconnect();
    void onreadready();
    void mstateChanged(QAbstractSocket::SocketState socketState);
    void refresh_mconbobox();

private slots:
    void on_btnlisten_clicked();

    void on_pushButton_4_clicked();


    void on_btnstoplisten_clicked();

    void on_btnout_clicked();

private:
    Ui::Widget *ui;
};
#endif // WIDGET_H
