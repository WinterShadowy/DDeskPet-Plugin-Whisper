#pragma once

#include <QWidget>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QCheckBox>
#include <QRadioButton>
#include <QFileDialog>
#include <QGroupBox>
#include <QComBobox>
#include "ConfigManager.h"

class TTSModelWidget : public QWidget
{
	Q_OBJECT
public:
	TTSModelWidget(QWidget* parent = nullptr);

private:
	QWidget* CreateTTSPage_GPT_SoVITS();
	QWidget* CreateTTSPage_SherpaOnnx();

private slots:
	void onSelectCkptFile();
	void onSelectPthFile();
	void onSelectWavFile();
	void onSelectRefAudioTextFile();
	void onSelectModelRoot_sherpaOnnx();
	void onSaveSetting();
private:
	QWidget* m_page;
	QTabWidget* m_tabWidget;
	QVBoxLayout* m_mainLayout;
	
	QLabel* m_label_prompt_TTS = nullptr;				// 提示语
	QPushButton* m_btn_save = nullptr;					// 保存按钮
	QRadioButton* m_radio_GPT_SoVITS = nullptr;			// GPT_SoVITS
	QRadioButton* m_radio_SherpaOnnx = nullptr;			// SherpaOnnx

	// GPT_SoVITS 相关控件
	QLabel* m_label_ckptFile = nullptr;
	QLabel* m_label_pthFile = nullptr;
	QLabel* m_label_wavFile = nullptr;
	QLabel* m_label_refAudioTextFile = nullptr;
	QLabel* m_label_ref_language = nullptr;
	QLabel* m_label_target_language = nullptr;

	QLineEdit* m_edit_ckptFile = nullptr;
	QLineEdit* m_edit_pthFile = nullptr;
	QLineEdit* m_edit_wavFile = nullptr;
	QLineEdit* m_edit_refAudioTextFile = nullptr;

	QPushButton* m_btn_ckptFile = nullptr;
	QPushButton* m_btn_pthFile = nullptr;
	QPushButton* m_btn_wavFile = nullptr;
	QPushButton* m_btn_refAudioTextFile = nullptr;

	QComboBox* m_combo_ref_language = nullptr;
	QComboBox* m_combo_target_language = nullptr;

	// SherpaOnnx 相关控件
	QRadioButton* m_radio_use_kokoro = nullptr; // 使用 kokoro
	QRadioButton* m_radio_use_vits = nullptr;		// 使用 vits

	QLabel* m_label_modelRoot_sherpaOnnx = nullptr;

	QLineEdit* m_edit_modelRoot_sherpaOnnx = nullptr;

	QPushButton* m_btn_modelRoot_sherpaOnnx = nullptr;

};