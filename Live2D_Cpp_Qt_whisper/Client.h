#pragma once

#include <QWidget>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QComboBox>
#include <QTimer>
#include <QWindow>
#include <QScrollArea>
#include <QKeySequence>
#include <QThread>
#include <windows.h>

#include "VTabWidget.h"
#include "QAppRecorder.h"
#include "QAppWhisper.h"
#include "ConfigManager.h"
#include "WidgetObjectNameList.h"
#include "qhotkey.h"
#include "TCPGateway.h"
#include "ColorPaletteCategoryWidget.h"
#include "OperationWindowWidget.h"
#include "ModelSelectorWidget.h"
#include "IconSelectorWidget.h"
#include "RequestSelectorWidget.h"
#include "CPUSelectorWidget.h"
#include "GPUSelectorWidget.h"
#include "TTSModelWidget.h"
#include "GPTSoVITSDebugWidget.h"
#include "QAppTTS.h"

// 仅贴出类中关键修改部分（其余保持不变）
class WhisperClient : public QWidget
{
    Q_OBJECT
public:
    explicit WhisperClient(QWidget* parent = nullptr);
    ~WhisperClient();
    void UseUI(bool state);
    void CreateMenu(bool show = false);
private:
    void _CreateMenu();
    QWidget* CreatedDeveloper();
    QWidget* CreateSetting();
    bool WaitForGPTSoVITSReady(int timeoutMs = 60000);

protected:
    bool eventFilter(QObject* obj, QEvent* ev) override;

private slots:
    void recvJson(const QJsonObject& json);
    void resetMenuSequence();

    void onHotkeyCtrlM();      // Ctrl+M 回调
    void onHotkeySpace();      // Space 回调（切换录音）
private:
    QHotkey* m_hkCtrlM = nullptr;
    QHotkey* m_hkSpace = nullptr;
    // UI
    VTabPageBar* m_vtab_Side = nullptr;
    FloatingWindow* m_floatingWindow = nullptr;
    ColorPaletteCategoryWidget* palette = nullptr;
    ModelSelectorWidget* m_modelSelector = nullptr;
    IconSelectorWidget* m_iconSelector = nullptr;
    RequestSelectorWidget* m_requestSelector = nullptr;
	TTSModelWidget* m_ttsModelSelector = nullptr;

    CPUSelectorWidget* m_cpuSelector = nullptr;
    GPUSelectorWidget* m_gpuSelector = nullptr;
    GPTSoVITSDebugWidget* m_gptSoVITSDebugWidget = nullptr;
    QWidget* m_widget = nullptr;

    // 录音机
    SimpleWavRecorder* m_recorder = nullptr;
    // key - CreateMenu
    bool m_keyPress_flag = false;
    int m_key2Press_count = 0;
    Qt::Key m_key = Qt::Key_Control;
    Qt::Key m_key2 = Qt::Key_M;
    QTimer* m_menuTimer = nullptr;

    // other
    unsigned int m_unRecordingMethod;
    bool m_bUseUI = false;
    bool m_bWavStart = false;
    quint32 m_processID;
    QTimer* m_poller = nullptr;  // 询问器，查询模型初始化是否完成
	QTimer* m_try_trans = nullptr; // 询问器，尝试进行转录
    unsigned short m_timerCount = 0;

signals:
    
    void toggleRecording(bool start);
public:
};