#include "QAppGPT_SoVITS.h"

TTS_TCP_Client::TTS_TCP_Client(QObject* parent) : 
	QObject(parent)
{
	this->m_socket = new QTcpSocket(this);

	connect(this->m_socket, &QTcpSocket::readyRead, this, &TTS_TCP_Client::onReadyRead);
	//connect(this->m_socket, &QTcpSocket::disconnected, this, &TTS_TCP_Client::reconnect);
    connect(this->m_socket, &QTcpSocket::errorOccurred, this, &TTS_TCP_Client::onError);

    this->m_socket->connectToHost("127.0.0.1", 19072);
    //qDebug() << "Connect Status:" << this->m_socket->state();
}

TTS_TCP_Client::~TTS_TCP_Client()
{
    SendJsonMessage(MessageType::MT_STOP_SERVER, "quit");
}

quint64 TTS_TCP_Client::SendJsonMessage(MessageType type, const QString& msg_body = "")
{
    QJsonObject obj;
    if (type == MessageType::MT_TRANS_TEXT)
    {
        obj["type"] = "trans_text";
		obj["message_body"] = msg_body;
        // 设置语音输出路径
        if(this->m_qstr_out_file.isEmpty() == false)
            obj["out_file"] = this->m_qstr_out_file;
        // 设置目标文本语言
        if(this->m_qstr_target_language.isEmpty() == false)
            obj["text_language"] = this->m_qstr_target_language;
        
        return _SendJsonMessage(obj);
    }
    switch (type)
    {
        case MessageType::MT_INIT_SERVER:
        {
            obj["type"] = "init_tts";  // 初始化TTS
            QJsonObject obj_msg_body;
            if (this->m_qstr_g_ckpt.isEmpty() == false ||
                this->m_qstr_s_pth.isEmpty() == false ||
                this->m_qstr_r_wav.isEmpty() == false ||
                this->m_qstr_pt_text.isEmpty() == false ||
                this->m_qstr_pl_language.isEmpty() == false
                )
            {
                obj_msg_body["g"] = this->m_qstr_g_ckpt;
                obj_msg_body["s"] = this->m_qstr_s_pth;
                obj_msg_body["r"] = this->m_qstr_r_wav;
                obj_msg_body["pt"] = this->m_qstr_pt_text;
                obj_msg_body["pl"] = this->m_qstr_pl_language;
            }
            else
            {
                qDebug() << "Init TTS Failed: g_ckpt or s_pth or r_wav or pt_text or pl_language is empty";
                return 0;
            }
            obj["message_body"] = obj_msg_body;
            
            return _SendJsonMessage(obj);
        }
        case MessageType::MT_STOP_SERVER:
        {
		    obj["type"] = "stop_gpt_sovits";
		    obj["message_body"] = msg_body;
            
            return _SendJsonMessage(obj);
        }
        default:
            return 0;
    }
}

QString TTS_TCP_Client::GetSynthesizedAudioPath()
{
	if (this->m_json_obj.contains("return_msg"))
		return this->m_json_obj["return_msg"].toString();
    return QString();
}

bool TTS_TCP_Client::GetInitStatus()
{
    return this->m_isInitSuccess;
}

bool TTS_TCP_Client::IsConnected()
{
	if (this->m_socket->state() == QTcpSocket::ConnectedState)
		return true;
    return false;
}

void TTS_TCP_Client::TryConnectToServer()
{
	if (this->m_socket == nullptr)
		this->m_socket = new QTcpSocket(this);
    if (this->m_socket->state() == QTcpSocket::ConnectedState || 
        this->m_socket->state() == QTcpSocket::ConnectingState)
        return;
    if(this->m_socket->state() == QTcpSocket::UnconnectedState)
	    this->m_socket->connectToHost("127.0.0.1", 19072);
	return;
}

void TTS_TCP_Client::Initialize()
{
    SendJsonMessage(MessageType::MT_INIT_SERVER, "init");
    return;
}

void TTS_TCP_Client::SetCKPT(QString path)
{
    this->m_qstr_g_ckpt = path;
    return;
}

void TTS_TCP_Client::SetPTH(QString path)
{
	this->m_qstr_s_pth = path;
	return;
}

void TTS_TCP_Client::SetRefWAV(QString path)
{
	this->m_qstr_r_wav = path;
	return;
}

void TTS_TCP_Client::SetRefWAVText(QString text)
{
    this->m_qstr_pt_text = text;
    return;
}

void TTS_TCP_Client::SetRefTextLanguage(QString RefTextLanguage)
{
	this->m_qstr_pl_language = RefTextLanguage;
	return;
}

void TTS_TCP_Client::SetOutFilePath(QString path)
{
    this->m_qstr_out_file = path;
    return;
}

void TTS_TCP_Client::SetTransTextTargetLanguage(QString target_language)
{
    this->m_qstr_target_language = target_language;
    return;
}

TTS_TCP_Client::TransTextState TTS_TCP_Client::GetTransTextState()
{
    return this->m_enum_trans_text_state;
}

void TTS_TCP_Client::onReadyRead()
{
    if (this->m_enum_trans_text_state == TransTextState::TTS_WORKING)
    {
        this->m_enum_trans_text_state = TransTextState::TTS_IDLE;  // 修改为空闲
    }
    QByteArray line;
    while (this->m_socket->canReadLine())
    {
        line = this->m_socket->readLine().trimmed();
        qDebug() << "Recv:" << line;
    }
   this->m_json_obj = QJsonDocument::fromJson(line).object();
   // 判断初始化状态
   if (this->m_json_obj.contains("type"))
   {
       QString type = this->m_json_obj["type"].toString();
	   if (type == "init_status" && this->m_json_obj.contains("return_msg"))
	   {
		   this->m_isInitSuccess = this->m_json_obj["return_msg"].toBool();
	   }
   }
   
   emit TTS_RecvJson(QJsonDocument::fromJson(line).object());
   return;
}

void TTS_TCP_Client::reconnect()
{
    if (!m_socket || m_socket->state() == QTcpSocket::ConnectedState)
        return;
    m_socket->connectToHost("127.0.0.1", 19072);
    return;
}

void TTS_TCP_Client::onError()
{
    QTimer::singleShot(1000, this, [this]() { 
        this->m_socket->connectToHost("127.0.0.1", 19072); 
        });
    return;
}

quint64 TTS_TCP_Client::_SendJsonMessage(QJsonObject& obj)
{
    if (this->m_enum_trans_text_state == TransTextState::TTS_IDLE)
    {
        this->m_enum_trans_text_state = TransTextState::TTS_WORKING;
    }
    else if (this->m_enum_trans_text_state == TransTextState::TTS_WORKING)
    {
        return 0;
    }
    else
    {
        return 0;
    }
    QByteArray data = QJsonDocument(obj).toJson() + "\n";

    quint64 len = this->m_socket->write(data);
    this->m_socket->flush();

    return len;
}

// ========== Tts_Engine_GPT_SoVIST ========== Tts_Engine_GPT_SoVIST ========== Tts_Engine_GPT_SoVIST ==========
Tts_Engine_GPT_SoVIST::Tts_Engine_GPT_SoVIST()
{
    m_audio = new QAudioOutput(this);
    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(m_audio); // 关联音频输出
}

Tts_Engine_GPT_SoVIST::~Tts_Engine_GPT_SoVIST()
{
}

Tts_Engine_GPT_SoVIST& Tts_Engine_GPT_SoVIST::instance()
{
    static Tts_Engine_GPT_SoVIST ins;
    return ins;
}

void Tts_Engine_GPT_SoVIST::PlayWav_GPT_SoVITS()
{
    QString qstr_wav_path = GetSynthesizedAudioPath();  // 获取WAV文件路径
    if (qstr_wav_path.isEmpty() || !QFile::exists(qstr_wav_path)) 
    {
        qWarning() << "WAV file not found:" << qstr_wav_path;
        return;
    }
    // 播放音频
    m_player->setSource(QUrl::fromLocalFile(qstr_wav_path));
    m_player->play();
    return;
}

quint32 Tts_Engine_GPT_SoVIST::GetWAVDuration(const QString& wavPath)
{
    return _GetWavDurationMs(wavPath);
}

bool Tts_Engine_GPT_SoVIST::TryTransText()
{
    if (this->m_try_trans_state == 0)
    {
        if(SendJsonMessage(Tts_Engine_GPT_SoVIST::MT_TRANS_TEXT, QString("你好")))
        {
            this->m_try_trans_state = 1; // 尝试中
            return true;
        }
    }
    else if (this->m_try_trans_state == 1)
    {
        if (Tts_Engine_GPT_SoVIST::instance().GetTransTextState()
            == Tts_Engine_GPT_SoVIST::TTS_IDLE)
        {
			this->m_try_trans_state = 2; // 已尝试
            return true;
        }
        else 
        {
            return false;
        }
    }
    else if(this->m_try_trans_state == 2)
    {
        return true;
    }
    return false;
}

int Tts_Engine_GPT_SoVIST::GetTryTransTextState()
{
    return this->m_try_trans_state;
}

qint64 Tts_Engine_GPT_SoVIST::_GetWavDurationMs(const QString& wavPath)
{
    QMediaPlayer player;
    QAudioOutput audio;
    player.setAudioOutput(&audio);

    player.setSource(QUrl::fromLocalFile(wavPath));

    QEventLoop loop;
    QObject::connect(&player, &QMediaPlayer::mediaStatusChanged, &player, [&](QMediaPlayer::MediaStatus status) {
            if (status == QMediaPlayer::LoadedMedia ||
                status == QMediaPlayer::InvalidMedia)
            {
                loop.quit();
            }
        });
    loop.exec();                   // 等到加载完成或失败

    return player.duration();      // 单位：ms
}

// ========== end ========== end ========== end =========== end =========== end ========= end ==========