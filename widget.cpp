#include "widget.h"
#include "ui_widget.h"

#include <QTcpSocket>
#include <QNetworkInterface>
#include <QMessageBox>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    // this->setLayout(ui->verticalLayout);
    server = new QTcpServer(this);
    connect(server,SIGNAL(newConnection()),this,SLOT(onnewClientconnect()));

    connect(ui->comboboxcliden,&mycombobox::oncomboboxclicked,this,&Widget::refresh_mconbobox);

    ui->btnstoplisten->setEnabled(false);
    ui->btnout->setEnabled(false);
    ui->pushButton_4->setEnabled(false);
    //[static] QList<QHostAddress> QNetworkInterface::allAddresses()
    QList<QHostAddress> hostip = QNetworkInterface::allAddresses();
    for(QHostAddress ip: hostip)
    {
        if(ip.protocol() == QAbstractSocket::IPv4Protocol)
            ui->comboBox_2->addItem(ip.toString());
        else continue;
    }



}

Widget::~Widget()
{
    delete ui;
}

void Widget::onnewClientconnect()
{

    if(server->hasPendingConnections())
    {
        QTcpSocket *newclientsockt = server->nextPendingConnection();
        qDebug()<<"client addr:"<<newclientsockt->peerAddress()<<"client port:"<<newclientsockt->peerPort();
        ui->textEditrev->insertPlainText("客户端地址:"+newclientsockt->peerAddress().toString()+
                                         "\n客户端端口号:"+QString::number(newclientsockt->peerPort())+"\n");

        connect(newclientsockt,SIGNAL(readyRead()),this,SLOT(onreadready()));
        //[signal] void QAbstractSocket::stateChanged(QAbstractSocket::SocketState socketState)
        connect(newclientsockt,SIGNAL(stateChanged(QAbstractSocket::SocketState)),
                this,SLOT(mstateChanged(QAbstractSocket::SocketState)));

        QString tmpstrig = QString("%1 : %2")
                               .arg(newclientsockt->peerAddress().toString())
                               .arg(QString::number(newclientsockt->peerPort()));
        ui->comboboxcliden->addItem(tmpstrig,QVariant::fromValue((void*) newclientsockt));
        ui->comboboxcliden->setCurrentText(tmpstrig);
        ui->pushButton_4->setEnabled(true);
    }
}

void Widget::onreadready()
{

    QObject *s = sender();

    QTcpSocket *newsocket = qobject_cast<QTcpSocket*>(s);
    QString port =  QString::number(newsocket->peerPort());
    QByteArray readdata = newsocket->readAll();

    ui->textEditrev->insertPlainText("客户端："+ port + "的信息："+readdata);

    ui->textEditrev->moveCursor(QTextCursor::End);
    ui->textEditrev->ensureCursorVisible();

}

void Widget::mstateChanged(QAbstractSocket::SocketState socketState)
{
    if(socketState == QAbstractSocket::UnconnectedState)
    {
        ui->textEditrev->insertPlainText("客户端已断开");
        QObject *s = sender();
        QTcpSocket *socket = qobject_cast<QTcpSocket*>(s);
        QString tmpstrig = QString("%1 : %2")
                               .arg(socket->peerAddress().toString())
                               .arg(QString::number(socket->peerPort()));

        int tempintIndex = ui->comboboxcliden->findText(tmpstrig);

        ui->comboboxcliden->removeItem(tempintIndex);

        socket->deleteLater();

        if(ui->comboboxcliden->count() <= 1)
        {
            ui->pushButton_4->setEnabled(false);
        }
    }
}

void Widget::refresh_mconbobox()
{
    ui->comboboxcliden->clear();

    ui->comboboxcliden->addItem("ALL",QVariant::fromValue((void*)nullptr));

    QList<QTcpSocket*> clients = server->findChildren<QTcpSocket*>();

    for(QTcpSocket* tmp : clients)
    {
        if(tmp->state() == QAbstractSocket::ConnectedState)
        {
            QString tmpstrig = QString("%1 : %2")
            .arg(tmp->peerAddress().toString())
                .arg(QString::number(tmp->peerPort()));
            ui->comboboxcliden->addItem(tmpstrig,QVariant::fromValue((void*)tmp));
        }

    }



    /*qDebug()<<"刷新";
    ui->comboboxcliden->clear();
    QList<QTcpSocket*> clients = server->findChildren<QTcpSocket*>();
    for(QTcpSocket* tmp:clients)
    {
        QString tmpstrig = QString("%1 : %2")
                               .arg(tmp->peerAddress().toString())
                               .arg(QString::number(tmp->peerPort()));
        ui->comboboxcliden->addItem(tmpstrig);
    }
    qDebug()<<"刷新";
    ui->comboboxcliden->addItem("ALL");*/
}




void Widget::on_btnlisten_clicked()
{
    int port = ui->lineEditport->text().toInt();
    if (!server->listen(QHostAddress(ui->comboBox_2->currentText()), port))
    {
        ui->btnlisten->setEnabled(true);
        qDebug() << "listen Error:" << server->errorString();
        QMessageBox msgBox;
        msgBox.setWindowTitle("监听失败");
        msgBox.setText("端口号被占用");
        msgBox.exec();
        return;
    }
    else
    {
        ui->btnlisten->setEnabled(false);
        qDebug() << "listen success";
        ui->btnstoplisten->setEnabled(true);
        ui->btnout->setEnabled(true);
    }
}


void Widget::on_pushButton_4_clicked()
{
    QString msg = ui->textEditsend->toPlainText();
    msg+="\r\n";
    if(msg.isEmpty())
        return;

    QVariant data = ui->comboboxcliden->currentData();

    QTcpSocket* targetTcpsocket = (QTcpSocket*)data.value<void*>();

    if(targetTcpsocket == nullptr)
    {
        QList<QTcpSocket*> clients = server->findChildren<QTcpSocket*>();
        for(QTcpSocket* tmp : clients)
        {
            tmp->write(msg.toUtf8());
        }
    }
    else
    {
        if(targetTcpsocket->state() == QAbstractSocket::ConnectedState)
        {
            targetTcpsocket->write(msg.toUtf8());
        }
    }
    /*
    QList<QTcpSocket*> clients = server->findChildren<QTcpSocket*>();
    if(ui->comboboxcliden->currentText() != "ALL" && currentclientIndex < clients.size())
    {
        clients[currentclientIndex]->write(ui->textEditsend->toPlainText().toStdString().c_str());
    }
    else
    {
        for(QTcpSocket* tmp:clients)
        {
            tmp->write(ui->textEditsend->toPlainText().toStdString().c_str());
        }
    }
    */

}


void Widget::on_btnstoplisten_clicked()
{
    QList<QTcpSocket*> clients = server->findChildren<QTcpSocket*>();
    for(QTcpSocket* tmp : clients)
    {
        if(tmp->state() == QAbstractSocket::ConnectedState)
            tmp->close();
    }
    server->close();
    ui->btnlisten->setEnabled(true);

    ui->btnstoplisten->setEnabled(false);

    ui->btnout->setEnabled(false);

    ui->pushButton_4->setEnabled(false);

}


void Widget::on_btnout_clicked()
{
    on_btnstoplisten_clicked();
    delete server;
    this->close();
}

