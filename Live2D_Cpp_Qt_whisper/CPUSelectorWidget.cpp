#include "CPUSelectorWidget.h"

CPUSelectorWidget::CPUSelectorWidget(QWidget* parent)
    : QWidget(parent)
{
    // 先创建子控件
    m_languageLabel = new QLabel("语言:");
    m_LanguageComboBox = new QComboBox();
    m_LanguageComboBox->addItems({ "zh", "us", "auto" });
    m_LanguageComboBox->setCurrentText(ConfigManager::instance().GetLanguage());

    m_max_text_ctx = new QLabel("最大上下文:");
    m_spinBox_max_text_ctx = new QSpinBox();
    m_spinBox_max_text_ctx->setRange(0, 65535);
    m_spinBox_max_text_ctx->setValue(ConfigManager::instance().GetMaxTextCTX());

    m_thread_num = new QLabel("CPU线程数:");
    m_spinBox_thread_num = new QSpinBox();
    m_spinBox_thread_num->setRange(0, 2048);
    m_spinBox_thread_num->setValue(ConfigManager::instance().GetThread_CPU());

    m_saveButton = new QPushButton("保存设置");
    connect(m_saveButton, &QPushButton::clicked, this, &CPUSelectorWidget::onSaveButtonClicked);

    // 2. 自己管理布局（不要传 parent）
    QVBoxLayout* mainLay = new QVBoxLayout(this);   // ← 关键：this
    mainLay->addWidget(m_languageLabel);
    mainLay->addWidget(m_LanguageComboBox);
    mainLay->addWidget(m_max_text_ctx);
    mainLay->addWidget(m_spinBox_max_text_ctx);
    mainLay->addWidget(m_thread_num);
    mainLay->addWidget(m_spinBox_thread_num);
    mainLay->addWidget(m_saveButton);
    mainLay->addStretch();   // 底部留空
}

CPUSelectorWidget::~CPUSelectorWidget()
{
}

void CPUSelectorWidget::onSaveButtonClicked()
{
	if (this->m_LanguageComboBox)
	{
		QString language = this->m_LanguageComboBox->currentText();
		ConfigManager::instance().SetLanguage(language);
	}
	if (this->m_spinBox_max_text_ctx)
	{
		int nMaxTextCTX = this->m_spinBox_max_text_ctx->value();
		ConfigManager::instance().SetMaxTextCTX(nMaxTextCTX);
	}
	if (this->m_spinBox_thread_num)
	{
		int nThreadNum = this->m_spinBox_thread_num->value();
		ConfigManager::instance().SetCPUThread(nThreadNum);
	}
}