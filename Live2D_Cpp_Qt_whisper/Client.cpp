#include "Client.h"

WhisperClient::WhisperClient(QWidget* parent) : 
    QWidget(parent)
{ 
    connect(TcpGateway::instance(), &TcpGateway::jsonReceived, this, &WhisperClient::recvJson);

    // 初始化Whisper
    WhisperEngine::instance().SetNumThreads(8);
    WhisperEngine::instance().SetGpuLayers(20); // 或 SetGpuLayers( -1 ) 表示不强制
    WhisperEngine::instance().SetUseMmap(true);
    std::string model_path = ConfigManager::instance().GetModelFullPath().toStdString();
    WhisperEngine::instance().InitializeAsync(model_path);

    // 注册打开菜单的快捷键，注册 Ctrl+M 全局热键
    m_hkCtrlM = new QHotkey(QKeySequence("Ctrl+M"), true, this); // true -> 立即注册
    connect(m_hkCtrlM, &QHotkey::activated, this, &WhisperClient::onHotkeyCtrlM);
    if (!m_hkCtrlM->isRegistered());

    // Recorder - 初始化录音机类
    this->m_recorder = new SimpleWavRecorder(this);

    m_recorder->setKey(Qt::Key_Space);
    /* qApp->installEventFilter(m_recorder);
    注册 Space 全局热键（作为切换录音）
    m_hkSpace = new QHotkey(QKeySequence(Qt::Key_Space), true, this);
    connect(m_hkSpace, &QHotkey::activated, this, &WhisperClient::onHotkeySpace);
    if (!m_hkSpace->isRegistered());*/

    this->m_floatingWindow = new FloatingWindow();
    this->m_floatingWindow->SetRecorder(m_recorder);
    this->m_floatingWindow->SetButtonable(false);
    this->m_floatingWindow->SetCloseIcon(ConfigManager::instance().GetFloatingWindowCloseIconPath());
    //QColor btnColor(r, g, b);
    //this->m_floatingWindow->SetButtonBkgColor(btnColor);

    // 文本转语音使用项目类型
    
    m_menuTimer = new QTimer(this);
    m_menuTimer->setSingleShot(true);
    m_menuTimer->setInterval(2000);
    connect(m_menuTimer, &QTimer::timeout, this, &WhisperClient::resetMenuSequence);


    // 初始化TTS
    if (ConfigManager::instance().UseSherpaModel())
    {
        TtsEngine::instance()->Initialize(ConfigManager::instance().GetSherpaModelPath(), TtsEngine::TTS_Engine_V1);
    }
    bool useGPTSoVits = ConfigManager::instance().UseGPTSoVitsModel();
    if (useGPTSoVits)
    {
        Tts_Engine_GPT_SoVIST::instance().SetCKPT(ConfigManager::instance().GetCKPTPath());
        Tts_Engine_GPT_SoVIST::instance().SetPTH(ConfigManager::instance().GetPTHPath());
        Tts_Engine_GPT_SoVIST::instance().SetRefWAV(ConfigManager::instance().GetReferenceAudioPath());
        Tts_Engine_GPT_SoVIST::instance().SetRefWAVText(ConfigManager::instance().GetReferenceAudioContent());
        Tts_Engine_GPT_SoVIST::instance().SetRefTextLanguage(ConfigManager::instance().GetReferenceAudioLanguage());
        Tts_Engine_GPT_SoVIST::instance().SetOutFilePath(ConfigManager::instance().GetOutWavsPath());
        Tts_Engine_GPT_SoVIST::instance().SetTransTextTargetLanguage(ConfigManager::instance().GetTargetLanguage());

    }

    // 启动半秒询问
    this->m_poller = new QTimer(this);
    this->m_try_trans = new QTimer(this);

    connect(m_poller, &QTimer::timeout, this, [this, useGPTSoVits] {
        if (this->m_timerCount == 121)  // 一分钟都还没完成初始化
        {
            m_poller->stop();
            m_poller->deleteLater();
        }
        if (useGPTSoVits)
        {
            if (Tts_Engine_GPT_SoVIST::instance().IsConnected())
            {
                Tts_Engine_GPT_SoVIST::instance().SendJsonMessage(Tts_Engine_GPT_SoVIST::MT_INIT_SERVER, "init");
            }
            else
            {
                Tts_Engine_GPT_SoVIST::instance().TryConnectToServer();
            }
        }
        //Tts_Engine_GPT_SoVIST::instance().TryTransText();
        if (TcpGateway::instance()->IsConnected())
        {
            if (WhisperEngine::instance().InitSucceeded() && 
                Tts_Engine_GPT_SoVIST::instance().GetInitStatus())
            {
                TcpGateway::instance()->ShowMessageOnModelWindow("网络连接与模型初始化已经完成\n正在加载语音引擎...");
                this->m_floatingWindow->SetButtonable(true);
                m_poller->stop();
                m_poller->deleteLater();
            }
        }
        ++m_timerCount;
        });


    m_poller->start(1500);   // 1500 ms 问一次
}

WhisperClient::~WhisperClient()
{
    if (m_hkCtrlM) 
    {
        if (m_hkCtrlM->isRegistered()) m_hkCtrlM->setRegistered(false);
        delete m_hkCtrlM;
        m_hkCtrlM = nullptr;
    }

    if (m_unRecordingMethod == PRESS_CLICK)
    {
        if (m_hkSpace)  // 检查空
        {
            if (m_hkSpace->isRegistered()) 
                m_hkSpace->setRegistered(false);
            delete m_hkSpace;
            m_hkSpace = nullptr;
        }
    }
}

void WhisperClient::UseUI(bool state)
{
    this->m_bUseUI = state;
    return;
}

void WhisperClient::CreateMenu(bool show)
{
    this->m_floatingWindow->show();
    this->m_floatingWindow->SetButtonBkgColor(ConfigManager::instance().GetRecorderButtonBkgColor());
    this->m_floatingWindow->SetCloseIcon(ConfigManager::instance().GetFloatingWindowCloseIconPath());
    if (show)
    {
        this->_CreateMenu();
        return;
    }
    if(this->m_bUseUI)
    {
        this->_CreateMenu();
        return;
    }
}

void WhisperClient::_CreateMenu()
{
    // 侧边栏
    this->m_vtab_Side = new VTabPageBar(this);
    this->m_vtab_Side->SetSideBarBorder();
    this->m_vtab_Side->SetButtonSpacing(0);

    // 各页面
    QWidget* m_page_setting = CreateSetting();
    QWidget* m_page_developer = nullptr;
    QScrollArea* scroll = nullptr;
    if (ConfigManager::instance().UseDeveloperPage())
    {
        m_page_developer = CreatedDeveloper();
        scroll = new QScrollArea();
        scroll->setWidget(m_page_developer);
        scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    }

    int count = 0;
    m_vtab_Side->AddItem("设置", m_page_setting);
    ++count;
    if (m_page_developer)
    {
        m_vtab_Side->AddItem("开发者页", scroll);
        ++count;
    }

    m_widget = new QWidget();
    m_widget->setWindowTitle("Plugin: Whisper Client");

    QVBoxLayout* mainLayout = new QVBoxLayout(m_widget);
    mainLayout->addWidget(m_vtab_Side);
    m_widget->resize(800, 200 * count);
    m_widget->show();
}
QWidget* WhisperClient::CreatedDeveloper()
{
    QWidget* widget_buf = new QWidget();

    QPlainTextEdit* edit_input = new QPlainTextEdit();  // 输入
    QPushButton* btn_send = new QPushButton("Send");    // 发送按钮
    btn_send->setObjectName("btn_send");
    QPushButton* btn_flushConnectStatus = new QPushButton("Flush");
	btn_flushConnectStatus->setObjectName(ONL::Developer::btn_flushConnectStatus);
    QLabel* label_linkStatus = new QLabel("连接状态");
    label_linkStatus->setObjectName(ONL::Developer::label_linkStatus);
    QHBoxLayout* hlay = new QHBoxLayout();  // 布局
    hlay->addWidget(label_linkStatus);
    hlay->addWidget(btn_send);
    hlay->addWidget(btn_flushConnectStatus);
    QRadioButton* radio_ai = new QRadioButton("使用AI");
    radio_ai->setObjectName(ONL::Developer::radio_AI);
    QRadioButton* radio_msg = new QRadioButton("显示消息");
    radio_msg->setObjectName(ONL::Developer::radio_MSG);
    QRadioButton* radio_pid = new QRadioButton("获取PID");
	radio_pid->setObjectName(ONL::Developer::radio_pid);
    QHBoxLayout* hlay_radio = new QHBoxLayout();
	hlay_radio->addWidget(radio_ai);
    hlay_radio->addWidget(radio_msg);
    hlay_radio->addWidget(radio_pid);
    QVBoxLayout* vlay_send = new QVBoxLayout();
    vlay_send->addLayout(hlay);
	vlay_send->addLayout(hlay_radio);
    vlay_send->addWidget(edit_input);

    QLabel* label_recv = new QLabel("Received Messages:");
    QPlainTextEdit* recvDisplay = new QPlainTextEdit();
    recvDisplay->setReadOnly(true);
    recvDisplay->setObjectName("recvDisplay");
    QVBoxLayout* vlay_recv = new QVBoxLayout();
    vlay_recv->addWidget(label_recv);
    vlay_recv->addWidget(recvDisplay);
    QHBoxLayout* hlay_server = new QHBoxLayout();
    hlay_server->addLayout(vlay_send);
    hlay_server->addLayout(vlay_recv);

    // wav
    QLabel* label_wav = new QLabel();
    QString str_wav = "Wav Content:";
    label_wav->setText(str_wav);
    QPlainTextEdit* edit_wavText = new QPlainTextEdit();
    edit_wavText->setReadOnly(true);
    QVBoxLayout* vlay_wav = new QVBoxLayout();
    vlay_wav->addWidget(label_wav);
    vlay_wav->addWidget(edit_wavText);
    QLabel* label_wavInfo = new QLabel("Wav Info:");
    QPushButton* btn_wav_start = new QPushButton("开始录音");
    QPlainTextEdit* edit_wavInfo = new QPlainTextEdit();
    QHBoxLayout* hlay_wav = new QHBoxLayout();
    hlay_wav->addWidget(label_wavInfo);
    hlay_wav->addWidget(btn_wav_start);
    QVBoxLayout* vlay_wavInfo = new QVBoxLayout();
    vlay_wavInfo->addLayout(hlay_wav);
    vlay_wavInfo->addWidget(edit_wavInfo);
    // wav 布局
    QHBoxLayout* hlay_wavInfo = new QHBoxLayout();
    hlay_wavInfo->addLayout(vlay_wavInfo);
    hlay_wavInfo->addLayout(vlay_wav);
    // 以上是垃圾代码 - time: 2025.11.10
    // ------------------------------------------------------------------------------------------------------------
    // 以下是不那么垃圾的代码 - time: 2025.12.1
    m_cpuSelector = new CPUSelectorWidget(this);
    m_gpuSelector = new GPUSelectorWidget(this);
    m_gptSoVITSDebugWidget = new GPTSoVITSDebugWidget(this);

    // 总的布局
    QVBoxLayout* vlay_server = new QVBoxLayout(widget_buf);
    vlay_server->addLayout(hlay_server);
    vlay_server->addLayout(hlay_wavInfo);
    vlay_server->addWidget(m_cpuSelector);
    vlay_server->addWidget(m_gpuSelector);
	vlay_server->addWidget(m_gptSoVITSDebugWidget);

    connect(btn_flushConnectStatus, &QPushButton::clicked, this, [this, label_linkStatus]() { 
        QString message;
		if (TcpGateway::instance()->IsConnected())
            message = "已连接";
		else
			message = "未连接";
        label_linkStatus->setText(message); 
        });

    connect(btn_send, &QPushButton::clicked, this, [this, edit_input, btn_send, label_linkStatus]() {
        if (TcpGateway::instance()->IsConnected() == false)
            return;
        QString raw = edit_input->toPlainText().trimmed();
        if (raw.isEmpty())
            return;
        int type = MSG_SHOW;
        QRadioButton* radio_buf = this->m_widget->findChild<QRadioButton*>(ONL::Developer::radio_AI);
        if (radio_buf->isChecked())
			type = MSG_AI;
        radio_buf = this->m_widget->findChild<QRadioButton*>(ONL::Developer::radio_MSG);
        if(radio_buf->isChecked())
			type = MSG_SHOW;
		radio_buf = this->m_widget->findChild<QRadioButton*>(ONL::Developer::radio_pid);
        if(radio_buf->isChecked())
            type = GET_PID;
		
        TcpGateway::instance()->SendJson(_message::instance()->CreateJsonMessage(type, raw));
        btn_send->setEnabled(false);
        btn_send->setText("Sending...");
        edit_input->clear();
        });
    connect(btn_wav_start, &QPushButton::clicked, this, [this, btn_wav_start]() {
        if (m_bWavStart)
        {
            m_bWavStart = false;
            btn_wav_start->setText("开始录音");
            this->m_recorder->stopRecording();
        }
        else
        {
            m_bWavStart = true;
            btn_wav_start->setText("结束录音");
            this->m_recorder->startRecording();
        }
        });

    return widget_buf;
}
QWidget* WhisperClient::CreateSetting()
{
    QWidget* widget = new QWidget();
    this->m_modelSelector = new ModelSelectorWidget();
    palette = new ColorPaletteCategoryWidget();
    palette->SetColor(ConfigManager::instance().GetRecorderButtonBkgColor());
    // 连接颜色修改信号
    connect(palette, &ColorPaletteCategoryWidget::colorChanged, this, [this](QColor color) {
        this->m_floatingWindow->SetButtonBkgColor(color);
        });
    m_iconSelector = new IconSelectorWidget();
    connect(m_iconSelector, &IconSelectorWidget::iconChange, this, [=]() {
        this->m_floatingWindow->SetCloseIcon(ConfigManager::instance().GetFloatingWindowCloseIconPath());
        });
    m_requestSelector = new RequestSelectorWidget();

	m_ttsModelSelector = new TTSModelWidget();

    QVBoxLayout* vlay_main = new QVBoxLayout(widget);
	vlay_main->addWidget(m_modelSelector);
    vlay_main->addWidget(palette);
    vlay_main->addWidget(m_iconSelector);
    vlay_main->addWidget(m_requestSelector);
	vlay_main->addWidget(m_ttsModelSelector);
    vlay_main->addStretch();
    return widget;
}

bool WhisperClient::WaitForGPTSoVITSReady(int timeoutMs)   // 默认 30 s
{
    //
    return true;
}
bool WhisperClient::eventFilter(QObject* obj, QEvent* ev)
{
    if (ev->type() == QEvent::KeyPress)
    {
        QKeyEvent* ke = static_cast<QKeyEvent*>(ev);
        if (ke->isAutoRepeat())
            return false; // 放行自动重复
        if (ke->key() == m_key2) 
        {
            bool ctrl_down = (ke->modifiers() & Qt::ControlModifier);
            if (ctrl_down) {
                ++m_key2Press_count;
                if (m_key2Press_count == 1) 
                {
                    m_menuTimer->start();
                }
                if (m_key2Press_count >= 2) 
                {
                    CreateMenu(true);
                    resetMenuSequence();
                    return true; // 拦截此事件
                }
                return false;
            }
        }
        // 其他按键都放行
        return false;
    }
    else if (ev->type() == QEvent::KeyRelease)
    {
        QKeyEvent* ke = static_cast<QKeyEvent*>(ev);
        if (ke->isAutoRepeat()) 
            return false;
        // Ctrl 松开时复位计数，但不要拦截（放行）
        if (ke->key() == m_key) 
        {
            resetMenuSequence();
            return false;
        }
        return false;
    }
    return false;
}
void WhisperClient::recvJson(const QJsonObject& json)
{
    if (json.contains("return_msg") && 
        json.contains("type") && 
        json.value("type") == REQUEST_AI)
    {
        QString message = json.value("return_msg").toString();
        if(ConfigManager::instance().UseSherpaModel())
        {
            TtsEngine::instance()->Synthesize(json.value("return_msg").toString());
        }
        else if (ConfigManager::instance().UseGPTSoVitsModel())
        {
            Tts_Engine_GPT_SoVIST::instance().SendJsonMessage(Tts_Engine_GPT_SoVIST::MT_TRANS_TEXT, message);

            // 轮询定时器
            QTimer  pollTimer;
            pollTimer.setSingleShot(true);
            pollTimer.setInterval(500);

            // 局部事件循环，阻塞 外部调用者
            QEventLoop loop;

            // 轮询槽
            auto checkState = [&]() {
                if (Tts_Engine_GPT_SoVIST::instance().GetTransTextState()
                    == Tts_Engine_GPT_SoVIST::TTS_IDLE)
                {
                    pollTimer.stop();
                    loop.quit();                // 结束阻塞
                }
                else
                {
                    pollTimer.start();          // 再次定时 500 ms
                }
                };

            QObject::connect(&pollTimer, &QTimer::timeout, checkState);

            pollTimer.start(); // 第一次立即启动
            loop.exec(); // 阻塞，直到 quit()

            Tts_Engine_GPT_SoVIST::instance().PlayWav_GPT_SoVITS();
        }
        TcpGateway::instance()->SendJson(_message::instance()->CreateJsonMessage(MSG_SHOW, message));
    }
	if (this->m_bUseUI)
	{
		QPushButton* btn_send = this->m_widget->findChild<QPushButton*>("btn_send");
		if(btn_send != nullptr)
        {
            btn_send->setText("Sent");
            btn_send->setEnabled(true);
        }
		QPlainTextEdit* recvDisplay = this->m_widget->findChild<QPlainTextEdit*>("recvDisplay");
        if(recvDisplay != nullptr)
        {
            QString _json = QJsonDocument(json).toJson();
            recvDisplay->appendPlainText(_json);
        }

	}
    return;
}

void WhisperClient::resetMenuSequence()
{
    m_key2Press_count = 0;
    m_keyPress_flag = false;
    if (m_menuTimer->isActive())
        m_menuTimer->stop();
}

void WhisperClient::onHotkeyCtrlM()
{
    CreateMenu(true);
}

void WhisperClient::onHotkeySpace()
{
    qDebug() << "Global hotkey Space activated (toggle recording)";
    // 切换录音：如果你有 recorder->isRecording() 接口请用，否则维护 m_bWavStart
    if (m_recorder) 
    {
        // 假定你实现了 isRecording()，否则用 m_bWavStart
        if (m_recorder->isRecording())
        {
            m_recorder->stopRecording();
        }
        else 
        {
            m_recorder->startRecording();
        }
    }
    else 
    {
        qWarning() << "Recorder is null";
    }
}