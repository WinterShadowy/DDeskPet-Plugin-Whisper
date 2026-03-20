#include "TTSModelWidget.h"

TTSModelWidget::TTSModelWidget(QWidget* parent) : 
	QWidget(parent)
{
	this->m_tabWidget = new QTabWidget();

	this->m_label_prompt_TTS = new QLabel("选择TTS项目：");
    this->m_radio_GPT_SoVITS = new QRadioButton("使用GPT_SoVITS");
	this->m_radio_GPT_SoVITS->setChecked(ConfigManager::instance().UseGPTSoVitsModel());
	this->m_radio_SherpaOnnx = new QRadioButton("使用SherpaOnnx");
	this->m_radio_SherpaOnnx->setChecked(ConfigManager::instance().UseSherpaModel());
	this->m_btn_save = new QPushButton("保存设置");
	connect(this->m_btn_save, &QPushButton::clicked, this, &TTSModelWidget::onSaveSetting);
	QHBoxLayout* hlayout_prompt_TTS = new QHBoxLayout();
	hlayout_prompt_TTS->addWidget(m_label_prompt_TTS);
	hlayout_prompt_TTS->addWidget(m_radio_GPT_SoVITS);
	hlayout_prompt_TTS->addWidget(m_radio_SherpaOnnx);
	hlayout_prompt_TTS->addWidget(m_btn_save);

	QWidget* page_GPT_SoVITS = CreateTTSPage_GPT_SoVITS();
	QWidget* page_SherpaOnnx = CreateTTSPage_SherpaOnnx();

	this->m_tabWidget->addTab(page_GPT_SoVITS, "GPT_SoVITS");
	this->m_tabWidget->addTab(page_SherpaOnnx, "SherpaOnnx");

	this->m_mainLayout = new QVBoxLayout(parent);
	this->m_mainLayout->addLayout(hlayout_prompt_TTS);
	this->m_mainLayout->addWidget(this->m_tabWidget);
	this->setLayout(this->m_mainLayout);
}

QWidget* TTSModelWidget::CreateTTSPage_GPT_SoVITS()
{
	QWidget* page = new QWidget();
	QLabel* label_tooltip = new QLabel("GPT_SoVITS TTS模型页面，默认使用CPU版本");
	// 检查点
	this->m_label_ckptFile = new QLabel("检查点文件(.ckpt)：");
	this->m_edit_ckptFile = new QLineEdit();
	this->m_edit_ckptFile->setReadOnly(true);
	this->m_edit_ckptFile->setText(ConfigManager::instance().GetCKPTPath());
	this->m_edit_ckptFile->setToolTip("检查点文件(.ckpt):" + ConfigManager::instance().GetCKPTPath());
	this->m_btn_ckptFile = new QPushButton("选择检查点文件");
	connect(this->m_btn_ckptFile, &QPushButton::clicked, this, &TTSModelWidget::onSelectCkptFile);
	QHBoxLayout* hlayout_ckpt = new QHBoxLayout();
	hlayout_ckpt->addWidget(this->m_label_ckptFile);
	hlayout_ckpt->addWidget(this->m_edit_ckptFile);
	hlayout_ckpt->addWidget(this->m_btn_ckptFile);
	// 模型
	this->m_label_pthFile = new QLabel("模型文件(.pth)：");
	this->m_edit_pthFile = new QLineEdit();
	this->m_edit_pthFile->setReadOnly(true);
	this->m_edit_pthFile->setText(ConfigManager::instance().GetPTHPath());
	this->m_edit_pthFile->setToolTip("模型文件(.pth):" + ConfigManager::instance().GetPTHPath());
	this->m_btn_pthFile = new QPushButton("选择模型文件");
	connect(this->m_btn_pthFile, &QPushButton::clicked, this, &TTSModelWidget::onSelectPthFile);
	QHBoxLayout* hlayout_pth = new QHBoxLayout();
	hlayout_pth->addWidget(this->m_label_pthFile);
	hlayout_pth->addWidget(this->m_edit_pthFile);
	hlayout_pth->addWidget(this->m_btn_pthFile);
	// 参考音频
	this->m_label_wavFile = new QLabel("参考音频文件(.wav)：");
	this->m_edit_wavFile = new QLineEdit();
	this->m_edit_wavFile->setReadOnly(true);
	this->m_edit_wavFile->setText(ConfigManager::instance().GetReferenceAudioPath());
	this->m_edit_wavFile->setToolTip("参考音频文件(.wav):" + ConfigManager::instance().GetReferenceAudioPath());
	this->m_btn_wavFile = new QPushButton("选择参考音频文件");
	connect(this->m_btn_wavFile, &QPushButton::clicked, this, &TTSModelWidget::onSelectWavFile);
	QHBoxLayout* hlayout_wav = new QHBoxLayout();
	hlayout_wav->addWidget(this->m_label_wavFile);
	hlayout_wav->addWidget(this->m_edit_wavFile);
	hlayout_wav->addWidget(this->m_btn_wavFile);
	// 参考音频文本
	this->m_label_refAudioTextFile = new QLabel("参考音频文本(.txt)：");
	this->m_edit_refAudioTextFile = new QLineEdit();
	this->m_edit_refAudioTextFile->setReadOnly(true);
	this->m_edit_refAudioTextFile->setText(ConfigManager::instance().GetReferenceAudioContentPath());
	QString toptip = "参考音频文本(.txt):" + ConfigManager::instance().GetReferenceAudioContentPath() + "\n" + 
		"文件内容：" + ConfigManager::instance().GetReferenceAudioContent();
	this->m_edit_refAudioTextFile->setToolTip(toptip);
	this->m_btn_refAudioTextFile = new QPushButton("选择参考音频文本文件");
	connect(this->m_btn_refAudioTextFile, &QPushButton::clicked, this, &TTSModelWidget::onSelectRefAudioTextFile);
	QHBoxLayout* hlayout_ref_audioText = new QHBoxLayout();
	hlayout_ref_audioText->addWidget(this->m_label_refAudioTextFile);
	hlayout_ref_audioText->addWidget(this->m_edit_refAudioTextFile);
	hlayout_ref_audioText->addWidget(this->m_btn_refAudioTextFile);
	// 参考语种
	this->m_label_ref_language = new QLabel("参考语种:");
	this->m_combo_ref_language = new QComboBox();
	this->m_combo_ref_language->addItems(ConfigManager::instance().GetLanguageList());
	this->m_combo_ref_language->setCurrentIndex(ConfigManager::instance().GetRefLanguageIndex());
	QHBoxLayout* hlayout_ref_language = new QHBoxLayout();
	hlayout_ref_language->addWidget(this->m_label_ref_language);
	hlayout_ref_language->addWidget(this->m_combo_ref_language);
	// 目标语种
	this->m_label_target_language = new QLabel("目标语种:");
	this->m_combo_target_language = new QComboBox();
	this->m_combo_target_language->addItems(ConfigManager::instance().GetLanguageList());
	this->m_combo_target_language->setCurrentIndex(ConfigManager::instance().GetTargetLanguageIndex());
	QHBoxLayout* hlayout_target_language = new QHBoxLayout();
	hlayout_target_language->addWidget(this->m_label_target_language);
	hlayout_target_language->addWidget(this->m_combo_target_language);
	// 语种布局
    QHBoxLayout* hlayout_language = new QHBoxLayout();
	hlayout_language->addLayout(hlayout_ref_language);
	hlayout_language->addLayout(hlayout_target_language);
	hlayout_language->addStretch();

	// 布局
	QVBoxLayout* vlayout = new QVBoxLayout();
	vlayout->addLayout(hlayout_ckpt);
	vlayout->addLayout(hlayout_pth);
	vlayout->addLayout(hlayout_wav);
	vlayout->addLayout(hlayout_ref_audioText);
	vlayout->addLayout(hlayout_language);

	QGroupBox* groupbox_gpt_sovits = new QGroupBox();
	groupbox_gpt_sovits->setLayout(vlayout);

	QVBoxLayout* pageLayout = new QVBoxLayout(page);
	pageLayout->addWidget(groupbox_gpt_sovits);

	return page;
}

QWidget* TTSModelWidget::CreateTTSPage_SherpaOnnx()
{
    QWidget* page = new QWidget();

	this->m_radio_use_kokoro = new QRadioButton("使用kokoro");
	this->m_radio_use_kokoro->setChecked(ConfigManager::instance().UseKokoro());
	this->m_radio_use_vits = new QRadioButton("使用vits");
	this->m_radio_use_vits->setChecked(ConfigManager::instance().UseVITS());
	QHBoxLayout* hlayout_prompt = new QHBoxLayout();
	hlayout_prompt->addWidget(this->m_radio_use_kokoro);
	hlayout_prompt->addWidget(this->m_radio_use_vits);

	this->m_label_modelRoot_sherpaOnnx = new QLabel("模型根目录：");
	this->m_edit_modelRoot_sherpaOnnx = new QLineEdit();
	this->m_edit_modelRoot_sherpaOnnx->setReadOnly(true);
	this->m_edit_modelRoot_sherpaOnnx->setText(ConfigManager::instance().GetSherpaOnnxModelPath());
	this->m_edit_modelRoot_sherpaOnnx->setToolTip("模型根目录:" + ConfigManager::instance().GetSherpaModelPath());
	this->m_btn_modelRoot_sherpaOnnx = new QPushButton("选择模型根目录");
	connect(this->m_btn_modelRoot_sherpaOnnx, &QPushButton::clicked, this, &TTSModelWidget::onSelectModelRoot_sherpaOnnx);
	QHBoxLayout* hlayout_modelRoot_sherpaOnnx = new QHBoxLayout();
	hlayout_modelRoot_sherpaOnnx->addWidget(this->m_label_modelRoot_sherpaOnnx);
	hlayout_modelRoot_sherpaOnnx->addWidget(this->m_edit_modelRoot_sherpaOnnx);
	hlayout_modelRoot_sherpaOnnx->addWidget(this->m_btn_modelRoot_sherpaOnnx);

	QVBoxLayout* vlayout = new QVBoxLayout();
	vlayout->addLayout(hlayout_prompt);
	vlayout->addLayout(hlayout_modelRoot_sherpaOnnx);

	QGroupBox* groupbox_sherpa = new QGroupBox();
	groupbox_sherpa->setLayout(vlayout);

	QVBoxLayout* pageLayout = new QVBoxLayout(page);
	pageLayout->addWidget(groupbox_sherpa);

	return page;
}

void TTSModelWidget::onSelectCkptFile()
{
	QString filePath = QFileDialog::getOpenFileName(
		this,
		"选择检查点文件",
		QDir::currentPath(),
		"检查点文件 (*.ckpt)"
	);
	if (!filePath.isEmpty())
	{
		this->m_edit_ckptFile->setText(filePath);
	}
	else
	{
		this->m_edit_ckptFile->clear();
	}
	return;
}

void TTSModelWidget::onSelectPthFile()
{
	QString filePath = QFileDialog::getOpenFileName(
		this,
		"选择模型文件",
		QDir::currentPath(),
		"模型文件 (*.pth)"
	);
	if (!filePath.isEmpty())
	{
		this->m_edit_pthFile->setText(filePath);
	}
	else
	{
		this->m_edit_pthFile->clear();
	}
	return;
}

void TTSModelWidget::onSelectWavFile()
{
	QString filePath = QFileDialog::getOpenFileName(
		this,
		"选择参考音频文件",
		QDir::currentPath(),
		"音频文件 (*.wav)"
	);
	if (!filePath.isEmpty())
	{
		this->m_edit_wavFile->setText(filePath);
	}
	else
	{
		this->m_edit_wavFile->clear();
	}
	return;
}

void TTSModelWidget::onSelectRefAudioTextFile()
{
	QString filePath = QFileDialog::getOpenFileName(
		this,
		"选择参考音频文本文件",
		QDir::currentPath(),
		"文本文件 (*.txt)"
	);
	if (!filePath.isEmpty())
	{
		this->m_edit_refAudioTextFile->setText(filePath);
	}
	else
	{
		this->m_edit_refAudioTextFile->clear();
	}
	return;
}

void TTSModelWidget::onSelectModelRoot_sherpaOnnx()
{
	QString filePath = QFileDialog::getExistingDirectory(
		this,
		"选择模型根目录",
		QDir::currentPath()
	);
	if (!filePath.isEmpty())
	{
		this->m_edit_modelRoot_sherpaOnnx->setText(filePath);
	}
	else
	{
		this->m_edit_modelRoot_sherpaOnnx->clear();
	}
	return;
}

void TTSModelWidget::onSaveSetting()
{
	QString content;
	if(this->m_edit_ckptFile)
	{
		content = this->m_edit_ckptFile->text();
		ConfigManager::instance().SetCKPTFilePath(content);
	}
	if(this->m_edit_pthFile)
	{
		content = this->m_edit_pthFile->text();
		ConfigManager::instance().SetPTHFilePath(content);
	}
	if(this->m_edit_wavFile)
	{
		content = this->m_edit_wavFile->text();
		ConfigManager::instance().SetReferenceAudio(content);
	}
	if (this->m_edit_refAudioTextFile)
	{
		content = this->m_edit_refAudioTextFile->text();
		ConfigManager::instance().SetRefAudioContentTextFilePath(content);
	}
	if (this->m_edit_modelRoot_sherpaOnnx)
	{
		content = this->m_edit_modelRoot_sherpaOnnx->text();
		ConfigManager::instance().SetSherapOnnxModelPath(content);
	}
	if (this->m_combo_ref_language)
	{
		content = this->m_combo_ref_language->currentText();
		ConfigManager::instance().SetRefAudioContentLanguage(content);
	}
	if (this->m_combo_target_language)
	{
		content = this->m_combo_target_language->currentText();
		ConfigManager::instance().SetTargetLanguage(content);
	}
	if (this->m_radio_GPT_SoVITS)
	{
		ConfigManager::instance().SetUseGPT_SoVits(this->m_radio_GPT_SoVITS->isChecked());
	}
	if (this->m_radio_SherpaOnnx)
	{
		ConfigManager::instance().SetUseSherpaOnnx(this->m_radio_SherpaOnnx->isChecked());
	}
	if(this->m_radio_use_kokoro && this->m_radio_use_vits)
	{
		QString qstr_pattern;
		if (this->m_radio_use_kokoro->isChecked())
			qstr_pattern = "KOKORO";
		if (this->m_radio_use_vits->isChecked())
			qstr_pattern = "VITS";
		ConfigManager::instance().SetSherpaOnnxPattern(qstr_pattern);
	}
}
