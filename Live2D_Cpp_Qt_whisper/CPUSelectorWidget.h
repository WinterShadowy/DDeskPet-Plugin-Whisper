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

class CPUSelectorWidget : public QWidget
{
	Q_OBJECT
public:
	explicit CPUSelectorWidget(QWidget* parent = nullptr);
	~CPUSelectorWidget();

private:
	QLabel* m_languageLabel;
	QLabel* m_max_text_ctx;
	QLabel* m_thread_num;
	QSpinBox* m_spinBox_thread_num;
	QSpinBox* m_spinBox_max_text_ctx;
	QComboBox* m_LanguageComboBox;
	QPushButton* m_saveButton;

private slots:
	void onSaveButtonClicked();
};