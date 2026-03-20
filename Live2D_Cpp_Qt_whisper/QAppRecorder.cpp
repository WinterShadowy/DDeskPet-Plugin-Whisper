/*
*
* ********  音频操作 制作录音        ********
* ********  By WangSZ                ********
* ********  2025/11/14               ********
* ********  V1.0                     ********
* ********  https://wang-sz.cn       ********
* * Github:https://github.com/WinterShadowy *
*
*/
#include "QAppRecorder.h"
#include <QStandardPaths>
#include <QDir>
#include <QDateTime>
#include <QDebug>
#include <QtEndian>
#ifdef _DEBUG
    #include <QMediaFormat>
    #include <QKeyEvent>
#else
    #include <QtMultimedia/qmediadevices.h>
    #include <Live2D_Cpp_Qt_whisper.h>
    #include <QKeyEvent>
#endif
SimpleWavRecorder::SimpleWavRecorder(QObject* parent)
    : QObject(parent)
{
    QDir dir(ConfigManager::instance().GetWavsPath());
    if (!dir.exists()) 
        dir.mkpath(ConfigManager::instance().GetWavsPath());
    connect(this, &SimpleWavRecorder::lastFileName, this, &SimpleWavRecorder::processAudio);
}

SimpleWavRecorder::~SimpleWavRecorder()
{
    if (m_recording)
        stopRecording();
}

void SimpleWavRecorder::setKey(int key)
{
    m_key = key;
    return;
}

void SimpleWavRecorder::startRecording()
{
    if (Tts_Engine_GPT_SoVIST::instance().GetTransTextState() == Tts_Engine_GPT_SoVIST::TTS_WORKING)
        return;
    if (m_recording) 
        return;

    // 打开文件
    QString fileName = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".wav";
    m_lastFile = QDir(ConfigManager::instance().GetInWavsPath()).absoluteFilePath(fileName);
    m_file = new QFile(m_lastFile);
    if (!m_file->open(QIODevice::WriteOnly)) 
    {
        //qDebug() << "Cannot open file for writing:" << m_lastFile;
        return;
    }

    // 配置音频格式（Whisper.cpp 默认 16kHz 单声道 16bit） 
    QAudioFormat fmt;
    fmt.setSampleRate(16000);
    fmt.setChannelCount(1);
    fmt.setSampleFormat(QAudioFormat::Float); 

    QAudioDevice dev = QMediaDevices::defaultAudioInput();
    if (!dev.isFormatSupported(fmt))
        fmt = dev.preferredFormat();          // 回退到系统推荐格式
    //qDebug() << "Recording format:" << fmt;

    // 开始采集
    m_audioSource = new QAudioSource(dev, fmt, this);
    m_audioSource->start(m_file);             // 直接写入文件
    writeWavHeader();                         // 先写占位头
    m_recording = true;
}

void SimpleWavRecorder::stopRecording()
{
    if (!m_recording) 
        return;
    m_audioSource->stop();
    finalizeWavHeader();
    m_file->close();
    delete m_file;
    m_file = nullptr;
    delete m_audioSource;
    m_audioSource = nullptr;
    m_recording = false;
    if(WhisperEngine::instance().InitSucceeded())
        emit lastFileName(this->m_lastFile);
}

QString SimpleWavRecorder::lastRecordingFilename() const
{
    return m_lastFile;
}

bool SimpleWavRecorder::isRecording()
{
    return this->m_recording;
}

bool SimpleWavRecorder::eventFilter(QObject* obj, QEvent* ev)
{
    if (ev->type() == QEvent::KeyPress)
    {
#ifdef _DEBUG
        auto* ke = static_cast<QKeyEvent*>(ev);
#else
		QKeyEvent* ke = static_cast<QKeyEvent*>(ev);
#endif
        if (ke->isAutoRepeat()) 
            return false;

        qDebug() << "[Recorder] KeyPress key=" << ke->key() << "mods=" << ke->modifiers();

        if (ke->key() == m_key) 
        {
            startRecording();
            return true; // 处理并拦截 Space press
        }
        return false; // 不是录音键，放行
    }
    else if (ev->type() == QEvent::KeyRelease)
    {
#ifdef _DEBUG
        auto* ke = static_cast<QKeyEvent*>(ev);
#else
        QKeyEvent* ke = static_cast<QKeyEvent*>(ev);
#endif
        if (ke->isAutoRepeat()) 
            return false;

        qDebug() << "[Recorder] KeyRelease key=" << ke->key() << "mods=" << ke->modifiers();

        if (ke->key() == m_key) 
        {
            stopRecording();
            return true; // 处理并拦截 Space release
        }
        return false;
    }
    return false;
}

void SimpleWavRecorder::processAudio(QString fileName)
{
    std::string path = fileName.toStdString();
    std::string result = WhisperEngine::instance().TranscribeFromWav(path, 120000);
    QString qresult = QString::fromStdString(result);
    TcpGateway::instance()->AutomaticallyProcessMessages(qresult);
}

// WAV 头
void SimpleWavRecorder::_writeWavHeader()
{
    m_file->write("RIFF----WAVEfmt ", 16);
    quint32 fmtLen = 16;                 // PCM
    quint16 audioFormat = 1;             // PCM
    quint16 channels = 1;
    quint32 sampleRate = 16000;
    quint16 bitsPerSample = 16;
    quint32 byteRate = sampleRate * channels * bitsPerSample / 8;
    quint16 blockAlign = channels * bitsPerSample / 8;

    m_file->write(reinterpret_cast<const char*>(&fmtLen), 4);
    m_file->write(reinterpret_cast<const char*>(&audioFormat), 2);
    m_file->write(reinterpret_cast<const char*>(&channels), 2);
    m_file->write(reinterpret_cast<const char*>(&sampleRate), 4);
    m_file->write(reinterpret_cast<const char*>(&byteRate), 4);
    m_file->write(reinterpret_cast<const char*>(&blockAlign), 2);
    m_file->write(reinterpret_cast<const char*>(&bitsPerSample), 2);
    m_file->write("data----", 8);        // 长度占位
}
void SimpleWavRecorder::writeWavHeader()
{
    /* ----- 只改这里 4 个量 ----- */
    const quint16 channels = 1;
    const quint32 sampleRate = 16000;
    const quint16 bitsPerSample = 32;          // 原来是 16
    const quint16 blockAlign = channels * sizeof(float); // 4
    const quint32 byteRate = sampleRate * blockAlign;  // 64000
    /* --------------------------- */

    m_file->write("RIFF----WAVEfmt ", 16);
    quint32 fmtLen = 16;              // PCM 头大小
    quint16 audioFormat = 3;          // 3 = IEEE_FLOAT (注意！不是 1)

    m_file->write(reinterpret_cast<const char*>(&fmtLen), 4);
    m_file->write(reinterpret_cast<const char*>(&audioFormat), 2);
    m_file->write(reinterpret_cast<const char*>(&channels), 2);
    m_file->write(reinterpret_cast<const char*>(&sampleRate), 4);
    m_file->write(reinterpret_cast<const char*>(&byteRate), 4);
    m_file->write(reinterpret_cast<const char*>(&blockAlign), 2);
    m_file->write(reinterpret_cast<const char*>(&bitsPerSample), 2);
    m_file->write("data----", 8);     // 长度稍后回填
}
void SimpleWavRecorder::finalizeWavHeader()
{
    const qint64 fileSize = m_file->size();
    const qint64 dataSize = fileSize - 44;

    // 填充 data 块长度
    m_file->seek(40);
    quint32 dataLen = static_cast<quint32>(dataSize);
    m_file->write(reinterpret_cast<const char*>(&dataLen), 4);

    // 填充 RIFF 块长度
    m_file->seek(4);
    quint32 riffLen = static_cast<quint32>(fileSize - 8);
    m_file->write(reinterpret_cast<const char*>(&riffLen), 4);
    return;
}