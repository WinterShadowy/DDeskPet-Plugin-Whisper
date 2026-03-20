
#pragma once
#include <QObject>
#include <QTcpSocket>
#include <QMutex>
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtNetwork/qtcpsocket.h>

#include "ConfigManager.h"
#include "QAppDefine.h"

class _message : public QObject
{
    Q_OBJECT
public:
    explicit _message(QObject* parent = nullptr);
    static _message* instance();
    QJsonObject CreateJsonMessage(int type, const QString& msg);
    QJsonObject JsonTemplate_GetPID();
};

class TcpGateway : public QObject
{
    Q_OBJECT
public:
    static TcpGateway* instance();          // ���̼�����
    void SendJson(const QJsonObject& obj);  // �̰߳�ȫ
    void ShowMessageOnModelWindow(const QString& msg);
    void AutomaticallyProcessMessages(const QString & msg);
    bool IsConnected() const;
signals:
    void jsonReceived(const QJsonObject& obj); // �յ�������
private:
    explicit TcpGateway(QObject* parent = nullptr);
    ~TcpGateway() = default;
    Q_DISABLE_COPY(TcpGateway)

    static TcpGateway* s_instance;
    static QMutex      s_mutex;

    QTcpSocket        m_sock;
    QByteArray        m_recvBuf;
    void onReadyRead();
    void onBytesWritten(qint64 bytes);
    void onDisconnected();
};