

#include "TCPGateway.h"
#include <QDebug>
#include <QCoreApplication>

// ========== _message ========== _message ========== _message ========== _message ==========
_message::_message(QObject* parent)
    : QObject(parent)
{
}

_message* _message::instance()
{
    static _message* _instance = new _message;
	if (_instance) 
        return _instance;
	return nullptr;
}

QJsonObject _message::CreateJsonMessage(int type, const QString& msg)
{
    QJsonObject obj;
    QJsonDocument doc = QJsonDocument::fromJson(msg.toUtf8());
    if (doc.isObject())
        obj = doc.object();
    else
        obj["message_body"] = msg;
    if (type == MSG_AI)
    {
        obj["type"] = REQUEST_AI;
    }
    else if (type == MSG_SHOW)
    {
        obj["type"] = SHOW_MSG;
    }
    else if(type == GET_PID)
    {
        obj["type"] = GET_PROCESS_INFO;
    }
    return obj;
}

QJsonObject _message::JsonTemplate_GetPID()
{
    QJsonObject obj;
    obj["message_body"] = "gu_gu_gu";
    obj["type"] = GET_PROCESS_INFO;
    return obj;
}

// ========== end ========== end ========== end ========== end ========== end ========== end ==========

// ========== TcpGateway ========== TcpGateway ========== TcpGateway ========== TcpGateway ==========
TcpGateway* TcpGateway::s_instance = nullptr;
QMutex TcpGateway::s_mutex;

TcpGateway* TcpGateway::instance()
{
    QMutexLocker locker(&s_mutex);
    if (!s_instance) 
    {
        s_instance = new TcpGateway; // �������ڵ����̽���
        s_instance->m_sock.connectToHost(QHostAddress::LocalHost, 19723);
    }
    return s_instance;
}

TcpGateway::TcpGateway(QObject* parent)
    : QObject(parent)
{
    connect(&m_sock, &QTcpSocket::readyRead, this, &TcpGateway::onReadyRead);
    connect(&m_sock, &QTcpSocket::bytesWritten, this, &TcpGateway::onBytesWritten);
    connect(&m_sock, &QTcpSocket::disconnected, this, &TcpGateway::onDisconnected);
}

bool TcpGateway::IsConnected() const
{
    return m_sock.state() == QAbstractSocket::ConnectedState;
}

void TcpGateway::SendJson(const QJsonObject& obj)
{
    QJsonObject objBuf = obj;
    objBuf.insert("about_show_message", ConfigManager::instance().GetDisplayTextStyleJson());
    QByteArray body = QJsonDocument(objBuf).toJson(QJsonDocument::Compact);
    QByteArray head;
    head.resize(4);
    quint32 netLen = qToBigEndian<quint32>(body.size());
    memcpy(head.data(), &netLen, 4);
    QByteArray pkt = head + body;
    // �̰߳�ȫд
    QMetaObject::invokeMethod(this, [this, pkt]() {
        m_sock.write(pkt);
        m_sock.flush();
        }, Qt::QueuedConnection);
}

void TcpGateway::ShowMessageOnModelWindow(const QString& msg)
{
	QJsonObject obj = _message::instance()->CreateJsonMessage(MSG_SHOW, msg);
	SendJson(obj);
}

void TcpGateway::AutomaticallyProcessMessages(const QString& msg)
{
    if (ConfigManager::instance().GetDefaultRequestType() == SHOW_MSG)
    {
		ShowMessageOnModelWindow(msg);
    }
    else if(ConfigManager::instance().GetDefaultRequestType() == REQUEST_AI)
	{
		QJsonObject obj = _message::instance()->CreateJsonMessage(MSG_AI, msg);
		SendJson(obj);
	}
}

void TcpGateway::onReadyRead()
{
    m_recvBuf.append(m_sock.readAll());
    while (m_recvBuf.size() >= 4) 
    {
        quint32 netLen;
        memcpy(&netLen, m_recvBuf.constData(), 4);
        quint32 expect = qFromBigEndian<quint32>(netLen);
        if (expect == 0 || expect > 100000) 
        { 
            m_recvBuf.clear(); 
            return;
        }
        if (m_recvBuf.size() < 4 + expect) 
            return;

        m_recvBuf.remove(0, 4);
        QByteArray body = m_recvBuf.left(expect);
        m_recvBuf.remove(0, expect);

        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(body, &err);
        qDebug() << doc.toJson(QJsonDocument::Compact);
        if (!err.error)
            emit jsonReceived(doc.object());
    }
}

void TcpGateway::onBytesWritten(qint64 bytes)
{
    Q_UNUSED(bytes)
}

void TcpGateway::onDisconnected()
{
    qWarning() << "TCP disconnected, quitting application.";
    if (QCoreApplication::instance())
    {
        QMetaObject::invokeMethod(QCoreApplication::instance(), "quit", Qt::QueuedConnection);
    }
}

// ========== end ========== end ========== end ========== end ========== end ========== end ==========