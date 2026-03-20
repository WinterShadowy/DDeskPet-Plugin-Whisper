#pragma once
#include <memory>
#include <QString>
#include <QMediaPlayer>
#include <cxx-api.h>
#include <c-api.h>
#include <mutex>

#include "ConfigManager.h"

using namespace sherpa_onnx::cxx;

class TTSEngine_BaseClass {
public:
	TTSEngine_BaseClass();
    ~TTSEngine_BaseClass();
  
    //  初始化TTS引擎
    virtual bool InitTTSEngine(const QString& modelRoot) = 0;  
    //  生成语音
    virtual QString Synthesize(const QString& text, int sid = -1, float speed = 1.0f) = 0;
    //  播放语音
    void PlayWav();
    void MakeWav(const std::string& text, int sid = -1, float speed = 1.0f);
    QString GetLastWavPath();
    //  检查模型文件
    int CheckModelFile(std::string model_path);
protected:
    OfflineTtsConfig m_config;
    std::unique_ptr<sherpa_onnx::cxx::OfflineTts> m_tts;
    int m_sid = -1;
    float m_speed = 1.0f;
    GeneratedAudio m_audio;
    QString m_lastWavPath;
    QString m_outputWavFilePath;
};

class TTSEngine_V1 : public virtual TTSEngine_BaseClass {
public:
    explicit TTSEngine_V1();
	~TTSEngine_V1();

    virtual bool InitTTSEngine(const QString& modelRoot) override;
	virtual QString Synthesize(const QString& text, int sid = -1, float speed = 1.0f) override;
};

class TTSEngine_V2 : public virtual TTSEngine_BaseClass {
public:
    explicit TTSEngine_V2();
	~TTSEngine_V2();

	virtual bool InitTTSEngine(const QString& modelRoot) override;
	virtual QString Synthesize(const QString& text, int sid = -1, float speed = 1.0f) override;
};

class TtsEngine final
{
public:
    enum Model {
        TTS_Engine_V1 = 0,
        TTS_Engine_V2 = 1
    };

    // 全局单例访问点
    static TtsEngine* instance();

    // 禁止拷贝
    TtsEngine(const TtsEngine&) = delete;
    TtsEngine& operator=(const TtsEngine&) = delete;

    // 一次性初始化，modelRoot 为模型根目录
    bool Initialize(const QString& modelRoot, Model m_InitTTSEngineVer = TTS_Engine_V1);

    // 核心接口：传入文本与模型类型，返回生成 wav 绝对路径；失败返回空串
    QString Synthesize(const QString& text, int sid = -1, float speed = 1.0f);
    void PlayWav(const QString& wavPath);
private:
    TtsEngine() = default;
    ~TtsEngine();
    
    bool m_bIsInit = false;     // 是否初始化
    Model m_enumModel = TTS_Engine_V1;

    std::unique_ptr<TTSEngine_V1> m_tts_v1;
    std::unique_ptr<TTSEngine_V2> m_tts_v2;
};