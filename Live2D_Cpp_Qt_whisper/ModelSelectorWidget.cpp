#include "ModelSelectorWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDir>
#include <QMessageBox>

ModelSelectorWidget::ModelSelectorWidget(QWidget* parent)
    : QWidget(parent)
{
    // 默认模型目录
    m_defaultModelDir = ConfigManager::instance().GetModelsPath();
    // 模型选择标签
    m_modelLabel = new QLabel("模型(只显示.bin文件):", this);
    // 模型选择组合框
    m_modelComboBox = new QComboBox(this);
    QDir dir(m_defaultModelDir);
    QStringList files = ConfigManager::instance().GetSSTModelsList();
    m_modelComboBox->addItems(files);
    connect(m_modelComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, &ModelSelectorWidget::onModelChanged);
    // 文件选择按钮
    m_browseButton = new QPushButton("浏览", this);
    connect(m_browseButton, &QPushButton::clicked, this, &ModelSelectorWidget::onBrowseClicked);
    // 自定义路径复选框
    m_useCustomPathCheckbox = new QCheckBox("使用自定义路径", this);
    // 初始化复选框状态
    m_useCustomPathCheckbox->setChecked(ConfigManager::instance().UseCustomPathModel());
    // 初始化按钮状态
    m_browseButton->setEnabled(m_useCustomPathCheckbox->isChecked());
    connect(m_useCustomPathCheckbox, &QCheckBox::checkStateChanged, this, [=]() {
        this->m_browseButton->setEnabled(this->m_useCustomPathCheckbox->isChecked());
        });
    
    // 布局
    QHBoxLayout* hLayout = new QHBoxLayout();
    hLayout->addWidget(m_modelLabel);
    hLayout->addWidget(m_modelComboBox);
    hLayout->addWidget(m_browseButton);
    hLayout->addWidget(m_useCustomPathCheckbox);

	// 模型路径标签
    m_modelPath = new QLabel("模型路径:");
    // 模型路径显示
    m_modelLineEdit = new QLineEdit(this);
    m_modelLineEdit->setReadOnly(true);
    if (ConfigManager::instance().UseCustomPathModel())
    {
		m_modelLineEdit->setText(ConfigManager::instance().GetCustomModelPath());
    }
    else
    {
        m_modelLineEdit->setText(ConfigManager::instance().GetModelFullPath());
    }
    // 保存按钮
    m_saveButton = new QPushButton("保存", this);
    m_saveButton->setMaximumWidth(40);
    connect(m_saveButton, &QPushButton::clicked, this, &ModelSelectorWidget::saveSettings);
    QHBoxLayout* hLayout_2 = new QHBoxLayout();
	hLayout_2->addWidget(m_modelPath);
	hLayout_2->addWidget(m_modelLineEdit);
    hLayout_2->addWidget(m_saveButton);

    QVBoxLayout* vLayout = new QVBoxLayout(this);
    vLayout->addLayout(hLayout);
    vLayout->addLayout(hLayout_2);
    setLayout(vLayout);

    // 默认选中第一个模型
    if (m_modelComboBox->count() > 0) 
    {
        m_modelComboBox->setCurrentIndex(0);
    }
}

QString ModelSelectorWidget::selectedModelPath() const
{
    if (m_useCustomPathCheckbox->isChecked()) 
    {
        return m_modelLineEdit->text();
    }
    else 
    {
        return m_defaultModelDir + "/" + m_modelComboBox->currentText();
    }
}

QString ModelSelectorWidget::selectedModelName() const
{
    return m_modelComboBox->currentText();
}

void ModelSelectorWidget::onBrowseClicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "选择模型文件", m_defaultModelDir, "模型文件 (*.bin)");
    if (!filePath.isEmpty()) 
    {
        m_modelLineEdit->setText(filePath);
        m_modelLineEdit->setToolTip(filePath);
    }
}

void ModelSelectorWidget::onModelChanged()
{
    QString modelPath = m_defaultModelDir + "/" + m_modelComboBox->currentText();
    m_modelLineEdit->setText(modelPath);
    m_modelLineEdit->setToolTip(modelPath);
}

void ModelSelectorWidget::saveSettings()
{
    // 弹出保存成功的消息框
    QMessageBox::information(this, "保存成功", "模型设置已保存");
    bool useCustomPath;
    // 保存使用自定义模型路径复选框
    if(m_useCustomPathCheckbox)
    {
        useCustomPath = m_useCustomPathCheckbox->isChecked();
        ConfigManager::instance().SetUseCustomPathModel(useCustomPath);
    }
    else
    {
        ConfigManager::instance().SetUseCustomPathModel(false);
    }
    // 保存自定义模型路径
    if (m_modelLineEdit)
    {
        QString path;
        if (useCustomPath)
        {
            path = this->m_modelLineEdit->text();
        }
        else
        {
            path = this->m_modelComboBox->itemData(this->m_modelComboBox->currentIndex()).toString();
        }
        ConfigManager::instance().SetCustomModelPath(path);
    }
}