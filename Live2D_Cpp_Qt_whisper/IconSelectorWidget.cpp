#include "IconSelectorWidget.h"

IconSelectorWidget::IconSelectorWidget(QWidget* parent) : 
	QWidget(parent)
{
	this->m_browseButton = new QPushButton("浏览本地文件");
	connect(this->m_browseButton, &QPushButton::clicked, this, &IconSelectorWidget::onBrowseClicked);
	this->m_useCustomIcon = new QCheckBox("使用自定义的图标");
	// 初始化按钮的状态
	this->m_useCustomIcon->setChecked(ConfigManager::instance().UseCustomIcon());
	connect(this->m_useCustomIcon, &QCheckBox::checkStateChanged, this, &IconSelectorWidget::onUseCustomIconChanged);
	this->m_browseButton->setEnabled(this->m_useCustomIcon->isChecked());
	this->m_save_use = new QPushButton("保存并使用");
	connect(this->m_save_use, &QPushButton::clicked, this, &IconSelectorWidget::onSaveUseClicked);

	QHBoxLayout* hLay_SetIcon = new QHBoxLayout();
	hLay_SetIcon->addWidget(this->m_browseButton);
	hLay_SetIcon->addWidget(this->m_useCustomIcon);
	hLay_SetIcon->addWidget(this->m_save_use);

	// 路径显示
	this->m_customIconPath = new QLineEdit();
	this->m_customIconPath->setReadOnly(true);  // 设置只读
	if (this->m_useCustomIcon->isChecked())
	{
		this->m_customIconPath->setText(ConfigManager::instance().GetCustomIconPath());
		this->m_customIconPath->setToolTip(ConfigManager::instance().GetCustomIconPath());
	}
	QVBoxLayout* vLay_SetIcon = new QVBoxLayout();
	vLay_SetIcon->addItem(hLay_SetIcon);
	vLay_SetIcon->addWidget(this->m_customIconPath);

	this->m_iconLabel = new QLabel("图标展示");
	this->m_displayIconLabel = new QLabel();
	this->m_displayIconLabel->setFixedSize(40, 40);
	if(this->m_useCustomIcon->isChecked())
	{
		SetLabelPixmap(ConfigManager::instance().GetCustomIconPath());
	}
	else
	{
		SetLabelPixmap(ConfigManager::instance().GetDefaultCloseIconPath());
	}
	QVBoxLayout* vLay_Icon = new QVBoxLayout();
	vLay_Icon->addWidget(this->m_iconLabel);
	vLay_Icon->addWidget(this->m_displayIconLabel);

	QHBoxLayout* hLay_main = new QHBoxLayout();
	hLay_main->addLayout(vLay_SetIcon);
	hLay_main->addLayout(vLay_Icon);

	setLayout(hLay_main);
}

IconSelectorWidget::~IconSelectorWidget()
{
}

void IconSelectorWidget::SetIcon(QString iconPath)
{
	this->SetLabelPixmap(iconPath);
}

void IconSelectorWidget::onBrowseClicked()
{
	QString filePath = QFileDialog::getOpenFileName(this, "选择图标文件", "", "图标文件 (*.ico *.png *.jpg *.jpeg)");
	if (!filePath.isEmpty())
	{
		this->SetLabelPixmap(filePath);
		this->m_customIconPath->setText(filePath);
		this->m_customIconPath->setToolTip(filePath);
	}
	return;
}

void IconSelectorWidget::onUseCustomIconChanged(int state)
{
	this->m_browseButton->setEnabled(state == Qt::Checked);
}

void IconSelectorWidget::onSaveUseClicked()
{
	if (this->m_useCustomIcon)
	{
		if (this->m_useCustomIcon->isChecked() && this->m_customIconPath)
		{
			QString path = this->m_customIconPath->text();
			ConfigManager::instance().SetCustomIconPath(path);
			ConfigManager::instance().SetUseCustomIcon(true);
			this->SetLabelPixmap(ConfigManager::instance().GetCustomIconPath());
		}
		else
		{
			ConfigManager::instance().SetUseCustomIcon(false);
			this->SetLabelPixmap(ConfigManager::instance().GetDefaultCloseIconPath());
		}
	}
	else
	{
		ConfigManager::instance().SetUseCustomIcon(false);
		this->SetLabelPixmap(ConfigManager::instance().GetDefaultCloseIconPath());
	}
	emit iconChange();
	return;
}

void IconSelectorWidget::SetLabelPixmap(const QString& imgPath)
{
	QPixmap pix(imgPath);
	if (pix.isNull()) 
	{                 // 路径错误或文件损坏
		qWarning() << "Failed to load image:" << imgPath;
		return;
	}

	// 让图片随 Label 大小变化而等比缩放
	pix = pix.scaled(this->m_displayIconLabel->size(),
		Qt::KeepAspectRatio,
		Qt::SmoothTransformation);

	this->m_displayIconLabel->setPixmap(pix);
	this->m_displayIconLabel->setScaledContents(true); // 如果希望永远填满 Label
}
