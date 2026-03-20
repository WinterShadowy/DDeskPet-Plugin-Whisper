#pragma once

#include <QLabel>
#include <QPushButton>
#include <QIcon>
#include <QCheckBox>
#include <QLineEdit>
#include <QWidget>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPixmap>

#include "ConfigManager.h"

class IconSelectorWidget : public QWidget
{
	Q_OBJECT
public:
	explicit IconSelectorWidget(QWidget* parent = nullptr);
	~IconSelectorWidget();

	void SetIcon(QString iconPath);

private slots:
	void onBrowseClicked();
	void onUseCustomIconChanged(int state);
	void onSaveUseClicked();

private:
	void SetLabelPixmap(const QString& imgPath);

private:
	QLabel* m_iconLabel;  // 图标展示标签
	QLabel* m_displayIconLabel;  // 图标展示标签
	QPushButton* m_browseButton;  // 浏览按钮	 
	QCheckBox* m_useCustomIcon;  // 是否使用自定义图标
	QLineEdit* m_customIconPath;  // 自定义图标路径
	QPushButton* m_save_use;  // 保存并使用

signals:
	void customIcon(QString path);
	void iconChange();
	void useDefaultIcon();
};