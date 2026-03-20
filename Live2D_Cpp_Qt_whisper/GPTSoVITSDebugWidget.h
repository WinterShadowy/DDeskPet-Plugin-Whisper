#pragma once
#include <QPushButton>
#include <QLabel>
#include <QPlainTextEdit>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTimer>
#include <QJsonObject>
#include <QRadioButton>
#include "QAppGPT_SoVITS.h"
#include "ConfigManager.h"

class GPTSoVITSDebugWidget : public QWidget
{
	Q_OBJECT
public:
	GPTSoVITSDebugWidget(QWidget* parent = nullptr);
	~GPTSoVITSDebugWidget() = default;

private slots:
	
	void onSendClicked();
	void onFlushClicked();
	void onPlayWAV();

private:
	QRadioButton* m_radio_init = nullptr;
	QRadioButton* m_radio_trans = nullptr;
	QRadioButton* m_radio_stop = nullptr;

	QPushButton* m_btn_flush = nullptr;
	QPushButton* m_btn_send = nullptr;
	QPushButton* m_btn_playWAV = nullptr;
	QLabel* m_label_prompt = nullptr;
	QLabel* m_label_recv = nullptr;

	QPlainTextEdit* m_textEdit_send = nullptr;
	QPlainTextEdit* m_textEdit_recv = nullptr;
	QTimer* m_timer = nullptr;

	int count = 0;
};