#pragma once

#include <QJsonObject>
#include <QMutex>
#include <QString>
#include <QColor>
#include <QJsonArray>

class ConfigManager {
public:
    static ConfigManager& instance();

    QJsonObject& GetData();
    bool UseDeveloperPage();
    // 获取快捷键
    QString GetCreateMenuHotKey();
    QString GetModelsPath();
    // 获取模型全路径
    QString GetModelFullPath();
    // 获取是否使用自定义路径模型
    bool UseCustomPathModel();
    // 获取自定义模型路径
    QString GetCustomModelPath();
    QString GetWavsPath();
    QStringList GetSSTModelsList();
    QColor GetRecorderButtonBkgColor();
    // 获取存放图标文件的文件夹路径
    QString GetIconPath();
   
    // 获取默认关闭图标
    QString GetDefaultCloseIconPath();
    // 获取浮窗关闭图标路径
    QString GetFloatingWindowCloseIconPath();
    // 获取是否使用自定义的图标
    bool UseCustomIcon();
    // 获取自定义图标路径
	QString GetCustomIconPath();
    // CPU
    // 获取目标语言
    QString GetLanguage();
    // max_text_ctx
    int GetMaxTextCTX();
    // thread
    int GetThread_CPU();
    // GPU
    // 获取是否使用GPU
    bool GetUseGPU();
    // 获取GPU设备
	int GetGPUDevice();
    // 获取默认请求类型
	QString GetDefaultRequestType();
    // 获取默认输出wavs路径
    QString GetOutWavsPath();
    // 获取输入wavs路径
	QString GetInWavsPath();
   // 获取Sherpa项目模型路径
    QString GetSherpaModelPath();
    // 获取GPT-SoVITS模型路径
	QString GetGPTSoVitsModelPath();
    // 是否使用Sherpa项目模型
	bool UseSherpaModel();
	// 是否使用GPT-SoVITS模型
    bool UseGPTSoVitsModel();
    // 获取ckpt文件路径
    QString GetCKPTPath();
    // 获取pth文件路径
    QString GetPTHPath();
    // 获取参考音频路径
    QString GetReferenceAudioPath();
    // 获取参考音频内容文本路径
    QString GetReferenceAudioContentPath();
    // 获取文本文件中的内容
    QString GetReferenceAudioContent();
    // 获取文本的语种
    QString GetReferenceAudioLanguage();
    // 获取目标语种
    QString GetTargetLanguage();
    // 获取语种列表
    QStringList GetLanguageList();
    // 获取参考文本语种 - 索引
    int GetRefLanguageIndex();
    // 获取目标文本语种 - 索引
    int GetTargetLanguageIndex();
    // 获取使用Sherap-Onnx模型的使用类型
    QString GetSherpaOnnxModelPattern();
    // 是否使用kokoro
    bool UseKokoro();
    // 是否使用VITS
    bool UseVITS();
    // 获取模型路径
    QString GetSherpaOnnxModelPath();
    // 获取模型名称
	QString GetSherpaOnnxModelName();
    QString GetSherpaOnnxPattern();
    // 获取显示文本的状态
    QJsonObject GetDisplayTextStyleJson();

    // 设置相关
    // 设置使用模型名称
    void SetModelName(const QString& modleName);
    // 设置录音按钮的背景颜色
    void SetRecorderButtonBkgColor(const int r, const int g, const int b);
    // 设置是否使用自定义模型
    void SetUseCustomPathModel(bool useCustomPathModel);
    // 设置自定义模型路径
    void SetCustomModelPath(const QString& customModelPath);
    // 设置是否使用自定义图标
	void SetUseCustomIcon(bool useCustomIcon);
	// 设置自定义图标路径
	void SetCustomIconPath(const QString& customIconPath);
    
    // CPU
    // 设置目标语言
    void SetLanguage(QString& qstr_Language);
    // 设置CPU线程数
    void SetCPUThread(int nThreadNum);
    // 设置max_text_ctx
    void SetMaxTextCTX(int nMaxTextCTX);

    // GPU
    // 设置是否使用GPU
    void SetUseGPU(bool useGPU);
    // 设置GPU设备
    void SetGPUDevice(int gpuDevice);
    // 设置默认请求类型
    void SetDefaultRequestType(const QString& defaultRequestType);
    // 设置使用开发者页
    void SetUseDeveloperPage(const bool useDeveloper);
    // 设置是否使用Sherpa-ONNX
    void SetUseSherpaOnnx(bool status);
    // 设置是否使用GPT-SoVITS
    void SetUseGPT_SoVits(bool status);
    // 设置ckpt文件路径
    void SetCKPTFilePath(QString qstr_ckptFilePath);
    // 设置pth文件路径
    void SetPTHFilePath(QString qstr_pthFilePath);
    // 设置参考音频文件路径
    void SetReferenceAudio(QString qstr_refAudioPath);
    // 设置参考音频内容文本文件路径
    void SetRefAudioContentTextFilePath(QString qstr_txtFilePath);
    // 设置参考文本的语种
    void SetRefAudioContentLanguage(QString qstr_txtLanguage);
    // 设置目标语种
    void SetTargetLanguage(QString qstr_targetLanguaget);
    // 设置Sherpa-Onnx使用的模型名
    void SetSherpaOnnxModelName(QString qstr_SherpaOnnxModelName);
    // 设置Sherap-Onnx模型文件路径
    void SetSherapOnnxModelPath(QString qstr_SherpaOnnxModelPath);
    // 设置Sherpa-Onnx的使用模式
    void SetSherpaOnnxPattern(QString qstr_SherpaOnnxPattern);
    ~ConfigManager();
private:
    ConfigManager();
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    QString m_exeDir;
    QString m_filePath;
    QJsonObject m_qjson_config;
    static QMutex m_mutex;
};