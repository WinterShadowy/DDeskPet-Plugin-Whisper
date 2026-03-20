#pragma once

#include "ConfigManager.h"
#include <QWidget>
#include <QSpinBox>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QComBoBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QCheckBox>

class GPUSelectorWidget : public QWidget
{
	Q_OBJECT
public:
	explicit GPUSelectorWidget(QWidget* parent = nullptr);
	~GPUSelectorWidget();

private:
	QLabel* m_gpuDeviceLabel = nullptr;
	QCheckBox* m_useGPU = nullptr;
	QLineEdit* m_deviceID;
	QPushButton* m_saveButton;

private slots:
	void onSaveButtonClicked();
};