#pragma once

#include <QRadioButton>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QPushButton>
#include <QMessageBox>

#include "ConfigManager.h"
#include "QAppDefine.h"

class RequestSelectorWidget : public QWidget
{
	Q_OBJECT
public:
	RequestSelectorWidget(QWidget* parent = nullptr);
	~RequestSelectorWidget();
	void SetDefaultRequestType(QString defaultRequestType);
private:
	QRadioButton* m_requestType_showMsg = nullptr;
	QRadioButton* m_requestType_requestAI = nullptr;
	QRadioButton* m_requestType_getPid = nullptr;
	QRadioButton* m_requestType_getJsonTmp = nullptr;
    QCheckBox* m_useDeveloperMode = nullptr;		// 开发者模式
	QPushButton* m_saveButton = nullptr;

	QString m_defaultRequestType = REQUEST_AI;
private slots:
	void onUseDeveloperModeChanged(bool checkStatus);
	void onShowMsgClicked(bool clickedStatus);
	void onRequestAIcClicked(bool clickedStatus);
	void onSaveButtonClicked();
};