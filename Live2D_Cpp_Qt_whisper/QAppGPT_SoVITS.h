#pragma once

#include <QTcpServer>
#include <QTcpSocket>
#include <QJsonObject>
#include <QJsonDocument>
#include <QString>
#include <QTimer>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QFile>
#include <QEventLoop>

#define TRANS_TEXT "trans_text"
#define STOP_TTS "stop_gpt_sovits"
#define INIT_TTS "init_tts"

class TTS_TCP_Client : public QObject
{
	Q_OBJECT
public:
	enum MessageType {
		MT_INIT_SERVER = 0,
		MT_TRANS_TEXT = 1,
		MT_STOP_SERVER = 2
	};
	enum TransTextState {
		TTS_IDLE = 0,		// 空闲
		TTS_WORKING = 1		// 正在合成
	};

	TTS_TCP_Client(QObject* parent = nullptr);
	~TTS_TCP_Client();

	//static TTS_TCP_Client& instance();
	quint64 SendJsonMessage(MessageType type, const QString& msg_body);
	QString GetSynthesizedAudioPath();   // 获取合成音频路径
	bool GetInitStatus();
	bool IsConnected();
	void TryConnectToServer();
	// 初始化模型
	void Initialize();
	void SetCKPT(QString path);
	void SetPTH(QString path);
	void SetRefWAV(QString path);
	void SetRefWAVText(QString text);
	void SetRefTextLanguage(QString RefTextLanguage);
	void SetOutFilePath(QString path);
	void SetTransTextTargetLanguage(QString target_language);
	// 获取TTS状态
	TransTextState GetTransTextState();
signals:
	void TTS_RecvJson(QJsonObject obj);

private slots:
	void onReadyRead();
	void reconnect();
	void onError();

private:
	quint64 _SendJsonMessage(QJsonObject& obj);

private:
	bool m_isInitSuccess = false;
	QTcpSocket* m_socket = nullptr;
	QTimer* m_reconnectTimer = nullptr;
	int  m_reconnectLeft = 0;
	QJsonObject m_json_obj;

	QString m_qstr_g_ckpt;		// 模型
	QString m_qstr_s_pth;		// 模型
	QString m_qstr_r_wav;		// 参考音频
	QString m_qstr_pt_text;		// 参考音频内容文本
	QString m_qstr_pl_language;	// 文本语言
	QString m_qstr_msg_body;	// 消息
	QString m_qstr_out_file;	// 输出wav文件的路径
	QString m_qstr_target_language;	// 目标语言

	enum TransTextState m_enum_trans_text_state = TTS_IDLE;
};


class Tts_Engine_GPT_SoVIST : public TTS_TCP_Client {
public:
	Tts_Engine_GPT_SoVIST();
	~Tts_Engine_GPT_SoVIST();

	static Tts_Engine_GPT_SoVIST& instance();

	void PlayWav_GPT_SoVITS();
	quint32 GetWAVDuration(const QString& wavPath);

	// 连接成功后尝试合成
	bool TryTransText();
	// 获取TTS状态
	int GetTryTransTextState();
private:
    qint64 _GetWavDurationMs(const QString& wavPath);
private:
	QMediaPlayer* m_player = nullptr;
	QAudioOutput* m_audio = nullptr;

	int m_try_trans_state = 0;	// 0: 未尝试，1: 尝试中，2: 已尝试
};