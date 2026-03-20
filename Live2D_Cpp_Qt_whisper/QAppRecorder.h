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
#pragma once
#include <QObject>
#ifdef _DEBUG
    #include <QMediaCaptureSession>
    #include <QMediaRecorder>
    #include <QAudioInput>
    #include <QKeySequence>
    #include <QMediaDevices>
    #include <QMediaFormat>
    #include <QAudioDevice>
    #include <QAudioSource>
#else
    #include <QtMultimedia/qaudiosource.h>
#endif
#include <QDateTime>
#include <QDir>

#include <QFile>
#include <QIODevice>
#include <QByteArray>

#include "ConfigManager.h"
#include "QAppWhisper.h"
#include "TCPGateway.h"
#include "QAppOnnx.h"
#include "QAppGPT_SoVITS.h"

class SimpleWavRecorder : public QObject
{
    Q_OBJECT
public:
    explicit SimpleWavRecorder(QObject* parent = nullptr);
    ~SimpleWavRecorder();

    /* 与旧 Recorder 相同接口 */
    void setKey(int key);
    Q_INVOKABLE void startRecording();

    Q_INVOKABLE void stopRecording();
    QString lastRecordingFilename() const;
    bool isRecording();

protected:
    bool eventFilter(QObject* obj, QEvent* ev) override;
private slots:
    void processAudio(QString fileName);
private:
    void _writeWavHeader();
    void writeWavHeader();
    void finalizeWavHeader();

    QAudioSource* m_audioSource = nullptr;
    QFile* m_file = nullptr;
    QByteArray m_buffer;          // 内存缓存
    int m_key = Qt::Key_Space;
    QString m_lastFile;
    bool m_recording = false;
    bool m_recorderStart = false;

signals:
    void lastFileName(QString filaPath);
};