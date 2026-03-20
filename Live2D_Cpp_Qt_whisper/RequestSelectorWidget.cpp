#include "RequestSelectorWidget.h"

RequestSelectorWidget::RequestSelectorWidget(QWidget* parent)
{
	m_requestType_showMsg = new QRadioButton("默认显示消息");
	if (ConfigManager::instance().GetDefaultRequestType() == SHOW_MSG)
	{
		m_requestType_showMsg->setChecked(true);
	}
	connect(m_requestType_showMsg, &QRadioButton::clicked, this, &RequestSelectorWidget::onShowMsgClicked);
	m_requestType_requestAI = new QRadioButton("默认请求AI");
	if (ConfigManager::instance().GetDefaultRequestType() == REQUEST_AI)
	{
		m_requestType_requestAI->setChecked(true);
	}
	connect(m_requestType_requestAI, &QRadioButton::clicked, this, &RequestSelectorWidget::onRequestAIcClicked);
	m_useDeveloperMode = new QCheckBox("使用开发者模式");
	m_useDeveloperMode->setChecked(ConfigManager::instance().UseDeveloperPage());
	connect(m_useDeveloperMode, &QCheckBox::checkStateChanged, this, &RequestSelectorWidget::onUseDeveloperModeChanged);
	m_saveButton = new QPushButton("保存设置");
	connect(m_saveButton, &QPushButton::clicked, this, &RequestSelectorWidget::onSaveButtonClicked);
	QHBoxLayout* layout_1 = new QHBoxLayout();
	layout_1->addWidget(m_requestType_showMsg);
	layout_1->addWidget(m_requestType_requestAI);
	layout_1->addWidget(m_useDeveloperMode);
	layout_1->addWidget(m_saveButton);

	QHBoxLayout* layout_2 = nullptr;
	if(ConfigManager::instance().UseDeveloperPage())
	{
		m_requestType_getJsonTmp = new QRadioButton("获取Json模板");
		m_requestType_getPid = new QRadioButton("获取PID");
		layout_2 = new QHBoxLayout();
		layout_2->addWidget(m_requestType_getJsonTmp);
		layout_2->addWidget(m_requestType_getPid);
		
	}
	QVBoxLayout* layout = new QVBoxLayout(parent);
	layout->addLayout(layout_1);
	if(ConfigManager::instance().UseDeveloperPage())
	    layout->addLayout(layout_2);
	setLayout(layout);
}

RequestSelectorWidget::~RequestSelectorWidget()
{
}

void RequestSelectorWidget::SetDefaultRequestType(QString defaultRequestType)
{
}

void RequestSelectorWidget::onUseDeveloperModeChanged(bool checkStatus)
{
	if(checkStatus)
	{
		int ret = QMessageBox::question(this,           // 父窗口
			"开发者页提示",         // 标题
			"是否开启开发者页？\n其中包含未经测试的内容，这可能会导致程序崩溃或损害您的设备 \
		\n启用开发者页对您设备的产生的影响开发者不承担任何责任！\n\n \
		什么是开发者页？开发者模式下可以方便开发者进行调试", // 内容
			QMessageBox::Ok | QMessageBox::Cancel, // 两个按钮
			QMessageBox::Ok);      // 默认按钮
		if (ret == QMessageBox::Ok)
		{
			m_useDeveloperMode->setChecked(true);
		}
		else
		{
			m_useDeveloperMode->setChecked(false);
		}
	}
	
}

void RequestSelectorWidget::onShowMsgClicked(bool clickedStatus)
{
	if (this->m_requestType_showMsg->isChecked())
	{
		this->m_defaultRequestType = SHOW_MSG;
	}
}

void RequestSelectorWidget::onRequestAIcClicked(bool clickedStatus)
{
	if (this->m_requestType_requestAI->isChecked())
	{
		this->m_defaultRequestType = REQUEST_AI;
	}
}

void RequestSelectorWidget::onSaveButtonClicked()
{
	ConfigManager::instance().SetUseDeveloperPage(this->m_useDeveloperMode->isChecked());
	ConfigManager::instance().SetDefaultRequestType(this->m_defaultRequestType);
}
