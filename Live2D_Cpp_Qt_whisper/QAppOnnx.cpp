#include "QAppOnnx.h"
#include <QDir>
#include <QFile>
#include <QDebug>

/*
* 
* TTSEngine_BaseClass
* 
*/

TTSEngine_BaseClass::TTSEngine_BaseClass()
{
    this->m_outputWavFilePath = ConfigManager::instance().GetOutWavsPath();
    if (!QDir(this->m_outputWavFilePath).exists())
    {
		QDir().mkpath(this->m_outputWavFilePath);
    }
    qDebug() << "m_outputWavFilePath:" << this->m_outputWavFilePath;
}

TTSEngine_BaseClass::~TTSEngine_BaseClass()
{
}

void TTSEngine_BaseClass::PlayWav()
{
    if (!QFile::exists(this->m_lastWavPath))
    {
        qWarning() << "wav not found" << this->m_lastWavPath;
        return;
    }
}

void TTSEngine_BaseClass::MakeWav(const std::string& text, int sid, float speed)
{
    this->m_sid = sid;
    this->m_speed = speed;  // larger -> faster in speech speed
    if (this->m_tts == nullptr)
    {
        qDebug() << "m_tts is nullptr";
		return;
    }
    this->m_audio = this->m_tts->Generate(text, this->m_sid, this->m_speed);
#if 0
    // If you don't want to use a callback, then please enable this branch
    GeneratedAudio audio = tts.Generate(text, this->m_sid, this->m_speed);
#else
    //GeneratedAudio audio = tts.Generate(text, sid, speed, ProgressCallback);
#endif
    this->m_lastWavPath = this->m_outputWavFilePath + 
        QString("/%1.wav")
        .arg(QDateTime::currentMSecsSinceEpoch());
    qDebug() << "LastWavPath:" << this->m_lastWavPath;
    WriteWave(this->m_lastWavPath.toStdString(), {this->m_audio.samples, this->m_audio.sample_rate});

    fprintf(stderr, "Input text is: %s\n", text.c_str());
    fprintf(stderr, "Speaker ID is is: %d\n", sid);
    fprintf(stderr, "Saved to: %s\n", this->m_lastWavPath.toStdString().c_str());
    return;
}

QString TTSEngine_BaseClass::GetLastWavPath()
{
    return this->m_lastWavPath;
}

int TTSEngine_BaseClass::CheckModelFile(std::string model_path)
{
    std::filesystem::path path(model_path);

    if (std::filesystem::exists(path)) 
    {
        return 0;
    }
    else 
    {
        return 1;
    }
}


/*
* TTSEngine_V1
*/
TTSEngine_V1::TTSEngine_V1() : 
	TTSEngine_BaseClass()
{
}

TTSEngine_V1::~TTSEngine_V1()
{
}

bool TTSEngine_V1::InitTTSEngine(const QString& modelRoot)
{
    std::string modelPath = modelRoot.toStdString() + "/";
    this->m_config.model.kokoro.model = modelPath + "model.onnx";
    this->m_config.model.kokoro.voices = modelPath + "voices.bin";
    this->m_config.model.kokoro.tokens = modelPath + "tokens.txt";
    this->m_config.model.kokoro.data_dir = modelPath + "espeak-ng-data";
    this->m_config.model.kokoro.dict_dir = modelPath + "dict";
    // 修正文件名拼写，去掉多余空格
    this->m_config.model.kokoro.lexicon =
        modelPath + "lexicon-us-en.txt," + modelPath + "lexicon-zh.txt";
    this->m_config.model.num_threads = 2;
    this->m_config.model.debug = 1;
    this->m_config.model.provider = "CUDAExecutionProvider";
    // 检查每个必须的文件/目录并打印具体缺失项
    bool ok = true;
    if (CheckModelFile(this->m_config.model.kokoro.model))
    {
        ok = false;
    }
    if (CheckModelFile(this->m_config.model.kokoro.voices)) 
    {
        ok = false;
    }
    if (CheckModelFile(this->m_config.model.kokoro.tokens)) 
    {
        ok = false;
    }
    if (CheckModelFile(this->m_config.model.kokoro.data_dir)) 
    {
        ok = false;
    }
    if (CheckModelFile(this->m_config.model.kokoro.dict_dir)) 
    {
        ok = false;
    }
    if (!ok)
        return false;

    // 正确创建 OfflineTts
    try 
    {
        sherpa_onnx::cxx::OfflineTts ptr = sherpa_onnx::cxx::OfflineTts::Create(this->m_config);

        // 将 ptr 移交给成员 unique_ptr
        this->m_tts = std::make_unique<sherpa_onnx::cxx::OfflineTts>(std::move(ptr)); // 移交ptr;
    }
    catch (const std::exception& e) 
    {
        return false;
    }
    catch (...) 
    {
        return false;
    }

    if (!m_tts)
    {
        return false;
    }
    return true;
}

QString TTSEngine_V1::Synthesize(const QString& text, int sid, float speed)
{
    this->MakeWav(text.toStdString(), sid, speed);
    return this->GetLastWavPath();
}

/*
* 
* TTSEngine_V2
* 
*/
TTSEngine_V2::TTSEngine_V2() : 
	TTSEngine_BaseClass()
{
}

TTSEngine_V2::~TTSEngine_V2()
{
}

bool TTSEngine_V2::InitTTSEngine(const QString& modelRoot)
{
    std::string modelPath = modelRoot.toStdString() + "/";
    
    this->m_config.model.vits.model = modelPath + "model.onnx";
    this->m_config.model.vits.lexicon = modelPath + "lexicon.txt";
    this->m_config.model.vits.tokens = modelPath + "tokens.txt";
    this->m_config.model.vits.dict_dir = modelPath + "dict";
    this->m_config.model.num_threads = 2;
    this->m_config.model.provider = "CUDAExecutionProvider";
    this->m_config.model.debug = 0;

    if (CheckModelFile(this->m_config.model.vits.model) ||
        CheckModelFile(this->m_config.model.vits.lexicon) ||
        CheckModelFile(this->m_config.model.vits.tokens) ||
        CheckModelFile(this->m_config.model.vits.dict_dir))
    {
        return false;
    }

    // 正确创建 OfflineTts
    try
    {
        sherpa_onnx::cxx::OfflineTts ptr = sherpa_onnx::cxx::OfflineTts::Create(this->m_config);

        // 将 ptr 移交给成员 unique_ptr
        this->m_tts = std::make_unique<sherpa_onnx::cxx::OfflineTts>(std::move(ptr)); // 移交ptr;
    }
    catch (const std::exception& e)
    {
        return false;
    }
    catch (...)
    {
        return false;
    }

    if (!m_tts)
    {
        return false;
    }
    return true;
}

QString TTSEngine_V2::Synthesize(const QString& text, int sid, float speed)
{
    this->MakeWav(text.toStdString(), sid, speed);
	return this->GetLastWavPath();
}

TtsEngine::~TtsEngine() = default;

TtsEngine* TtsEngine::instance()
{
    static TtsEngine ins;
    return &ins;
}

bool TtsEngine::Initialize(const QString& modelRoot, Model m_InitTTSEngineVer)
{
    QDir dir(modelRoot);
    qDebug() << "modelRoot" << modelRoot;
    if (!dir.exists())
    {
        dir.mkpath(".");
    }
    if (this->m_bIsInit == false)
    {
        switch (m_InitTTSEngineVer)
        {
            case TtsEngine::TTS_Engine_V1: 
            {
			    this->m_tts_v1 = std::make_unique<TTSEngine_V1>();
			    this->m_bIsInit = this->m_tts_v1->InitTTSEngine(modelRoot);
                this->m_enumModel = TTS_Engine_V1;
                return this->m_bIsInit;
            }
            case TtsEngine::TTS_Engine_V2:
            {
                this->m_tts_v2  = std::make_unique<TTSEngine_V2>();
				this->m_bIsInit = this->m_tts_v2->InitTTSEngine(modelRoot);
                this->m_enumModel = TTS_Engine_V2;
                return this->m_bIsInit;
            }
            default:
                break;
        }
    }
    return false;
}

QString TtsEngine::Synthesize(const QString& text, int sid, float speed)
{
    if(this->m_bIsInit == false)
    {
        return QString("Not initialized");
    }
    std::string utf8_text = text.toUtf8().constData();
    switch (this->m_enumModel)
    {
        case TtsEngine::TTS_Engine_V1:
        {
            if(!this->m_tts_v1)
				return QString("Not initialized");
            this->m_tts_v1->MakeWav(utf8_text, sid, speed);
            return this->m_tts_v1->GetLastWavPath();
        }
        case TtsEngine::TTS_Engine_V2:
        {
            if(!this->m_tts_v2)
				return QString("Not initialized");
            this->m_tts_v2->MakeWav(utf8_text, sid, speed);
            return this->m_tts_v2->GetLastWavPath();
        }
        default:
            break;
    }
    return QString("Unknown model");
}

void TtsEngine::PlayWav(const QString& wavPath)
{
    if (this->m_bIsInit == false)
    {
        return;
    }
    switch (this->m_enumModel)
    {
        case TtsEngine::TTS_Engine_V1:
        {
			if (!this->m_tts_v1)
				return;
            this->m_tts_v1->PlayWav();
            return;
        }
        case TtsEngine::TTS_Engine_V2:
		{
            if (!this->m_tts_v2)
                return;
            this->m_tts_v2->PlayWav();
			return;
		}
        default:
            break;
    }
}
