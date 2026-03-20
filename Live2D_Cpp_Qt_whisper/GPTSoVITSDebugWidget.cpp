#include "GPTSoVITSDebugWidget.h"

GPTSoVITSDebugWidget::GPTSoVITSDebugWidget(QWidget* parent) :
	QWidget(parent)
{
	this->m_btn_send = new QPushButton("发送");
	connect(this->m_btn_send, &QPushButton::clicked, this, &GPTSoVITSDebugWidget::onSendClicked);
    this->m_btn_flush = new QPushButton("刷新");
	connect(this->m_btn_flush, &QPushButton::clicked, this, &GPTSoVITSDebugWidget::onFlushClicked);
	this->m_label_prompt = new QLabel("未连接");
	QHBoxLayout* hlayout_prompt = new QHBoxLayout();
	hlayout_prompt->addWidget(this->m_btn_send);
	hlayout_prompt->addWidget(this->m_btn_flush);
	hlayout_prompt->addWidget(this->m_label_prompt);
	// 发送模式
	this->m_radio_init = new QRadioButton("初始化");
	this->m_radio_init->setChecked(true);
	this->m_radio_trans = new QRadioButton("合成音频");
	this->m_radio_trans->setChecked(false);
	this->m_radio_stop = new QRadioButton("停止服务器");
	this->m_radio_stop->setChecked(false);
	QHBoxLayout* hlayout_mode = new QHBoxLayout();
	hlayout_mode->addWidget(this->m_radio_init);
	hlayout_mode->addWidget(this->m_radio_trans);
	hlayout_mode->addWidget(this->m_radio_stop);
	// 输入框
	this->m_textEdit_send = new QPlainTextEdit();
	// 布局
	QVBoxLayout* vlayout_send = new QVBoxLayout();
	vlayout_send->addLayout(hlayout_prompt);
	vlayout_send->addLayout(hlayout_mode);
	vlayout_send->addWidget(this->m_textEdit_send);
	// 输出框
	this->m_label_recv = new QLabel("接收信息:");
	this->m_btn_playWAV = new QPushButton("播放");
	connect(this->m_btn_playWAV, &QPushButton::clicked, this, &GPTSoVITSDebugWidget::onPlayWAV);
	QHBoxLayout* hlayout_recv = new QHBoxLayout();
	hlayout_recv->addWidget(this->m_label_recv);
	hlayout_recv->addWidget(this->m_btn_playWAV);
	this->m_textEdit_recv = new QPlainTextEdit();
	// 布局
	QVBoxLayout* vlayout_recv = new QVBoxLayout();
	vlayout_recv->addLayout(hlayout_recv);
	vlayout_recv->addWidget(this->m_textEdit_recv);
	
	// 总布局
	QHBoxLayout* hlayout = new QHBoxLayout();
	hlayout->addLayout(vlayout_send);
	hlayout->addLayout(vlayout_recv);

	// 刷新Timer
	this->m_timer = new QTimer(this);
	connect(m_timer, &QTimer::timeout, this, &GPTSoVITSDebugWidget::onFlushClicked);
	this->m_timer->start(2000);
	setLayout(hlayout);
}

void GPTSoVITSDebugWidget::onSendClicked()
{
	if (this->m_radio_init->isChecked())
	{
		Tts_Engine_GPT_SoVIST::instance().SendJsonMessage(Tts_Engine_GPT_SoVIST::MT_INIT_SERVER, "init");
	}
	else if(this->m_radio_trans->isChecked())
	{
		QString text = this->m_textEdit_send->toPlainText();
		Tts_Engine_GPT_SoVIST::instance().SendJsonMessage(Tts_Engine_GPT_SoVIST::MT_TRANS_TEXT, text);
		this->m_textEdit_send->clear();
	}
	else if (this->m_radio_stop->isChecked())
	{
		Tts_Engine_GPT_SoVIST::instance().SendJsonMessage(Tts_Engine_GPT_SoVIST::MT_STOP_SERVER, "quit");
	}
}

void GPTSoVITSDebugWidget::onFlushClicked()
{
	QString prompt = QString("刷新计数：%1 - ").arg(this->count++);
	if (Tts_Engine_GPT_SoVIST::instance().IsConnected())
	{
		this->m_label_prompt->setText(prompt + "已连接");
	}
	else
	{
		this->m_label_prompt->setText(prompt + "未连接");
	}
}

void GPTSoVITSDebugWidget::onPlayWAV()
{
	Tts_Engine_GPT_SoVIST::instance().PlayWav_GPT_SoVITS();
	return;
}