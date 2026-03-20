#include "GPUSelectorWidget.h"

GPUSelectorWidget::GPUSelectorWidget(QWidget* parent) : 
	QWidget(parent)
{
	m_useGPU = new QCheckBox("使用GPU加速");
	m_useGPU->setChecked(ConfigManager::instance().GetUseGPU());

	m_gpuDeviceLabel = new QLabel("GPU设备ID:");
	m_deviceID = new QLineEdit();
	m_deviceID->setValidator(new QIntValidator(0, 999, this));
	m_deviceID->setText(QString::number(ConfigManager::instance().GetGPUDevice()));

	m_saveButton = new QPushButton("保存设置");
	connect(m_saveButton, &QPushButton::clicked, this, &GPUSelectorWidget::onSaveButtonClicked);

	QHBoxLayout *hLayout = new QHBoxLayout();
	hLayout->addWidget(m_useGPU);
	hLayout->addWidget(m_gpuDeviceLabel);
	hLayout->addWidget(m_deviceID);
	hLayout->addWidget(m_saveButton);
	hLayout->addStretch();
	setLayout(hLayout);
}

GPUSelectorWidget::~GPUSelectorWidget()
{
}

void GPUSelectorWidget::onSaveButtonClicked()
{
	if (m_useGPU)
	{
		ConfigManager::instance().SetUseGPU(m_useGPU->isChecked());
	}
	if (m_deviceID)
	{
		ConfigManager::instance().SetGPUDevice(m_deviceID->text().toInt());
	}
}