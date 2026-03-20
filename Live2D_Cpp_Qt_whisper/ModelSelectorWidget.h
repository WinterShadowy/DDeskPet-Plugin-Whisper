#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QCheckBox>
#include <QFileDialog>
#include <QLabel>
#include "ConfigManager.h"

class ModelSelectorWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ModelSelectorWidget(QWidget* parent = nullptr);

    QString selectedModelPath() const;  // 获取当前选中的模型路径
    QString selectedModelName() const;  // 获取当前选中的模型名称

public slots:
    void saveSettings();  // 保存设置的槽函数

private slots:
    void onBrowseClicked();  // 文件选择按钮点击
    void onModelChanged();   // 组合框选中项变化

private:
    QComboBox* m_modelComboBox;
    QPushButton* m_browseButton;
    QLineEdit* m_modelLineEdit;
    QCheckBox* m_useCustomPathCheckbox;
    QPushButton* m_saveButton;
    QLabel* m_modelLabel;
    QLabel* m_modelPath;

    QString m_defaultModelDir;  // 默认模型目录
};