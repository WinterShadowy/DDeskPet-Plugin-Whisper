#include "ConfigManager.h"
#include <QFile>
#include <QJsonDocument>
#include <QCoreApplication>
#include <QDir>
#include <QDebug>

QMutex ConfigManager::m_mutex;

ConfigManager& ConfigManager::instance() 
{
    static ConfigManager instance;
    return instance;
}

QJsonObject& ConfigManager::GetData()
{
    return m_qjson_config;
}

bool ConfigManager::UseDeveloperPage()
{
    if (this->m_qjson_config.contains("show_debug_window") == false)
        return false;
    return this->m_qjson_config["show_debug_window"].toBool();
}

QString ConfigManager::GetCreateMenuHotKey()
{
    if(this->m_qjson_config.contains("create_menu_hot_key") == false)
		return "";
    QString hotkey = this->m_qjson_config["create_menu_hot_key"].toString();
    if (hotkey.isEmpty() == false)
        return hotkey;
    return "Ctrl+M";
}

/*
* 此函数会返回一个绝对路径
* 绝对路径是在相对于exe文件路径上处理的
*/
QString ConfigManager::GetModelsPath()
{
    if(m_qjson_config.contains("model_info") == false)
        return QDir::cleanPath(m_exeDir + "/models/");
    QJsonObject buf = m_qjson_config["model_info"].toObject();
    if (buf.contains("models_path"))
        return QDir::cleanPath(m_exeDir + '/' + buf["models_path"].toString());
    return QDir::cleanPath(m_exeDir + "/models/");
}

QString ConfigManager::GetModelFullPath()
{
    if (m_qjson_config.contains("model_info") == false)
        return QString();
    QJsonObject buf = m_qjson_config["model_info"].toObject();
    if (buf.contains("model_name"))
        return QDir::toNativeSeparators(QDir::cleanPath(GetModelsPath() + '/' + buf["model_name"].toString()));
    return QString();
}

bool ConfigManager::UseCustomPathModel()
{
    if (m_qjson_config.contains("model_info") == false)
        return false;
    QJsonObject buf = m_qjson_config["model_info"].toObject();
    if (buf.contains("model_name"))
        return buf["use_custom_model"].toBool();
    return false;
}

QString ConfigManager::GetCustomModelPath()
{
    if (m_qjson_config.contains("model_info") == false)
        return QString("");
    QJsonObject buf = m_qjson_config["model_info"].toObject();
    if (buf.contains("custom_model_path"))
        return buf["custom_model_path"].toString();
    return QString("");
}

QString ConfigManager::GetWavsPath()
{
    if(this->m_qjson_config.contains("trans_wav") == false)
		return QString("./wavs");
    QJsonObject buf = this->m_qjson_config["trans_wav"].toObject();
	if (buf.contains("wav_files_path"))
		return QDir::cleanPath(this->m_exeDir + buf["wav_files_path"].toString());
    return QString("./wavs");
}

QStringList ConfigManager::GetSSTModelsList()
{
	QString modelsPath = this->GetModelsPath();
    QDir dir(modelsPath);

    // 如果目录不存在就返回空列表
    if (!dir.exists())
        return QStringList();

    // 设置过滤条件
    dir.setNameFilters({ "*.bin" });
    dir.setFilter(QDir::Files | QDir::Readable);

    QFileInfoList files = dir.entryInfoList();

    QStringList list;
    list.reserve(files.size());
    for (const QFileInfo& file : files)
        list << file.fileName();
    return list;
}

QColor ConfigManager::GetRecorderButtonBkgColor()
{
    if(this->m_qjson_config.contains("recorder_btn_bkg_color") == false)
        return QColor(255, 51, 51);
    QJsonObject buf = this->m_qjson_config["recorder_btn_bkg_color"].toObject();
	if (buf.contains("red") && buf.contains("green") && buf.contains("blue"))
		return QColor(buf["red"].toInt(), buf["green"].toInt(), buf["blue"].toInt());
	return QColor(255, 51, 51);

}

QString ConfigManager::GetIconPath()
{
    if (this->m_qjson_config.contains("icon_info") == false)
        return QString("./img/");
    QJsonObject buf = this->m_qjson_config["icon_info"].toObject();
	if (buf.contains("icon_path"))
		return QDir::cleanPath(m_exeDir + '/' + buf["icon_path"].toString());
    return QString("./img/");
}

QString ConfigManager::GetDefaultCloseIconPath()
{
    if (this->m_qjson_config.contains("icon_info") == false)
        return QString("./img/close.png");
    QJsonObject buf = this->m_qjson_config["icon_info"].toObject();
    if (buf.contains("icon_file_name"))
        return QDir::cleanPath(GetIconPath() + '/' + buf["icon_file_name"].toString());
    return QString("./img/close.png");
}

QString ConfigManager::GetFloatingWindowCloseIconPath()
{
    if (UseCustomIcon())
    {
        return GetCustomIconPath();
    }
    else
    {
        return GetDefaultCloseIconPath();
    }
}

bool ConfigManager::UseCustomIcon()
{
    if (this->m_qjson_config.contains("icon_info") == false)
    {
		return false;
    }
    QJsonObject buf = this->m_qjson_config["icon_info"].toObject();
	if (buf.contains("use_custom_icon"))
		return buf["use_custom_icon"].toBool();
    return false;
}

QString ConfigManager::GetCustomIconPath()
{
    if(this->m_qjson_config.contains("icon_info") == false)
		return QString("");
	QJsonObject buf = this->m_qjson_config["icon_info"].toObject();
	if (buf.contains("custom_icon_path"))
		return buf["custom_icon_path"].toString();
    return QString("");
}

QString ConfigManager::GetLanguage()
{
	if (this->m_qjson_config.contains("language") == false)
		return QString("zh");
	QJsonObject buf = this->m_qjson_config["language"].toObject();
	if (buf.contains("language"))
		return buf["language"].toString();
    return QString("zh");
}

int ConfigManager::GetMaxTextCTX()
{
	if (this->m_qjson_config.contains("cpu_info") == false)
		return -1;
	QJsonObject buf = this->m_qjson_config["cpu_info"].toObject();
	if (buf.contains("max_text_ctx"))
		return buf["max_text_ctx"].toInt();
    return -1;
}

int ConfigManager::GetThread_CPU()
{
    if (this->m_qjson_config.contains("cpu_info") == false)
        return 1;
	QJsonObject buf = this->m_qjson_config["cpu_info"].toObject();
	if (buf.contains("thread"))
		return buf["thread"].toInt();
    return 1;
}

bool ConfigManager::GetUseGPU()
{
    if (this->m_qjson_config.contains("gpu_info") == false)
		return false;
	QJsonObject buf = this->m_qjson_config["gpu_info"].toObject();
	if (buf.contains("use_gpu"))
		return buf["use_gpu"].toBool();
    return false;
}

int ConfigManager::GetGPUDevice()
{
    if(this->m_qjson_config.contains("gpu_info") == false)
		return 0;
	QJsonObject buf = this->m_qjson_config["gpu_info"].toObject();
	if (buf.contains("gpu_device"))
		return buf["gpu_device"].toInt();
    return 0;
}

QString ConfigManager::GetDefaultRequestType()
{
	if (this->m_qjson_config.contains("default_purpose_of_text") == false)
		return QString("request_ai");
	return this->m_qjson_config["default_purpose_of_text"].toString();
}

QString ConfigManager::GetOutWavsPath()
{
    if(this->m_qjson_config.contains("trans_wav") == false)
        return QString("./wavs/out_wavs");
    QJsonObject buf = this->m_qjson_config["trans_wav"].toObject();
    if (buf.contains("out_wav_file_path") == false || 
        buf.contains("wav_files_path") == false)
    {
        return "./wavs/out_wavs";
    }
    return QDir::cleanPath(m_exeDir + '/' + buf.value("wav_files_path").toString() + buf.value("out_wav_file_path").toString());
}

QString ConfigManager::GetInWavsPath()
{
    if(this->m_qjson_config.contains("trans_wav") == false)
        return QString("./wavs/in_wavs");
	QJsonObject buf = this->m_qjson_config["trans_wav"].toObject();
	if (buf.contains("in_wav_file_path") == false)
	{
		return "./wavs/in_wavs";
	}
	return QDir::cleanPath(m_exeDir + '/' + buf.value("wav_files_path").toString() + buf.value("in_wav_file_path").toString());
}

QString ConfigManager::GetSherpaModelPath()
{
    if (this->m_qjson_config.contains("model_info") == false)
    {
        return QString("./models/Sherpa-ONNX-Models");
    }
    QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
    if(buf.contains("Sherpa-ONNX"))
	{
		buf = buf["Sherpa-ONNX"].toObject();
		if (buf.contains("model_root_path_sherpa_onnx"))
		{
			return GetModelsPath() + buf["model_root_path_sherpa_onnx"].toString();
		}
        else
        {
			return QString("./models/Sherpa-ONNX-Models");
        }
	}
	return QString("./models/Sherpa-ONNX-Models");
}

QString ConfigManager::GetGPTSoVitsModelPath()
{
    if (this->m_qjson_config.contains("model_info") == false)
    {
        return QString("./models/GPT-SoVITS-Models");
    }
    QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
    if (buf.contains("GPT-SoVITS"))
    {
		buf = buf["GPT-SoVITS"].toObject();
		if (buf.contains("model_root_path_gpt_sovits"))
		{
			return GetModelsPath() + buf["model_root_path_gpt_sovits"].toString();
		}
		else
		{
			return QString("./models/GPT-SoVITS-Models");
		}
    }
    return QString("./models/GPT-SoVITS-Models");
}

bool ConfigManager::UseSherpaModel()
{
    if (this->m_qjson_config.contains("model_info") == false)
    {
        return false;
    }
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("Sherpa-ONNX"))
	{
		buf = buf["Sherpa-ONNX"].toObject();
		if (buf.contains("use_sherpa_onnx"))
		{
			return buf["use"].toBool();
		}
		else
		{
			return false;
		}
	}
    return false;
}

bool ConfigManager::UseGPTSoVitsModel()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return false;
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("GPT-SoVITS"))
	{
		buf = buf["GPT-SoVITS"].toObject();
		if (buf.contains("use"))
		{
			return buf["use"].toBool();
		}
		else
		{
			return false;
		}
	}
    return false;
}

QString ConfigManager::GetCKPTPath()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString();
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("GPT-SoVITS"))
	{
		buf = buf["GPT-SoVITS"].toObject();
		if (buf.contains("model_ckpt_file_path"))
		{
			return buf["model_ckpt_file_path"].toString();
		}
		else
		{
			return QString();
		}
	}
    return QString();
}

QString ConfigManager::GetPTHPath()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString();
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("GPT-SoVITS"))
	{
		buf = buf["GPT-SoVITS"].toObject();
		if (buf.contains("model_pth_file_path"))
		{
			return buf["model_pth_file_path"].toString();
		}
		else
		{
			return QString();
		}
	}
	return QString();
}

QString ConfigManager::GetReferenceAudioPath()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString();
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("GPT-SoVITS"))
	{
		buf = buf["GPT-SoVITS"].toObject();
		if (buf.contains("model_ref_audio_file_path"))
		{
			return buf["model_ref_audio_file_path"].toString();
		}
		else
		{
			return QString();
		}
	}
	return QString();
}

QString ConfigManager::GetReferenceAudioContentPath()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString();
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("GPT-SoVITS"))
	{
		buf = buf["GPT-SoVITS"].toObject();
		if (buf.contains("model_ref_audio_content_text_file_path"))
		{
			return buf["model_ref_audio_content_text_file_path"].toString();
		}
		else
		{
			return QString();
		}
	}
	return QString();
}

QString ConfigManager::GetReferenceAudioContent()
{
	QFile file(GetReferenceAudioContentPath());
	if (file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		QByteArray raw = file.readAll();	// 读取文件
		file.close();
		QString content = QString::fromUtf8(raw);
		return content;
	}
	return QString();
}

QString ConfigManager::GetReferenceAudioLanguage()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString("all_zh");
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("GPT-SoVITS"))
	{
		buf = buf["GPT-SoVITS"].toObject();
		if (buf.contains("model_ref_audio_content_language"))
		{
			return buf["model_ref_audio_content_language"].toString();
		}
		else
		{
			return QString("all_zh");
		}
	}
	return QString("all_zh");
}

QString ConfigManager::GetTargetLanguage()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString("all_zh");
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("GPT-SoVITS"))
	{
		buf = buf["GPT-SoVITS"].toObject();
		if (buf.contains("model_target_language"))
		{
			return buf["model_target_language"].toString();
		}
		else
		{
			return QString("all_zh");
		}
	}
	return QString("all_zh");
}

QStringList ConfigManager::GetLanguageList()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QStringList();
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();

	if (buf.contains("language_list"))
	{
		QJsonArray arrBuf = buf["language_list"].toArray();
		QStringList list;
		for (int i = 0; i < arrBuf.size(); i++)
		{
			list << arrBuf[i].toString();
		}
		return list;
	}
	else
	{
		return QStringList();
	}
	return QStringList();
}

int ConfigManager::GetRefLanguageIndex()
{
	QStringList list = this->GetLanguageList();

	for (int i = 0; i < list.size(); i++)
	{
		if (list[i] == this->GetReferenceAudioLanguage())
		{
			return i;
		}
	}
	return 0;
}
int ConfigManager::GetTargetLanguageIndex()
{
	QStringList list = this->GetLanguageList();

	for (int i = 0; i < list.size(); i++)
	{
		if (list[i] == this->GetTargetLanguage())
		{
			return i;
		}
	}
	return 0;
}
QString ConfigManager::GetSherpaOnnxModelPattern()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString();
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("Sherpa-ONNX"))
	{
		buf = buf["Sherpa-ONNX"].toObject();
		if (buf.contains("pattern"))
		{
			return buf["pattern"].toString();
		}
		else
		{
			return QString();
		}
	}
	return QString();
}

bool ConfigManager::UseKokoro()
{
	if(GetSherpaOnnxModelPattern().toUpper() == "KOKORO")
		return true;
	return false;
}

bool ConfigManager::UseVITS()
{
	if (GetSherpaOnnxModelPattern().toUpper() == "VITS")
		return true;
	return false;
}

QString ConfigManager::GetSherpaOnnxModelPath()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString();
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("Sherpa-ONNX"))
	{
		buf = buf["Sherpa-ONNX"].toObject();
		if (buf.contains("model_path"))
		{
			return buf["model_path"].toString();
		}
		else
		{
			return QString();
		}
	}
	return QString();
}

QString ConfigManager::GetSherpaOnnxModelName()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString();
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("Sherpa-ONNX"))
	{
		buf = buf["Sherpa-ONNX"].toObject();
		if (buf.contains("model_name"))
		{
			return buf["model_name"].toString();
		}
		else
		{
			return QString();
		}
	}
	return QString();
}

QString ConfigManager::GetSherpaOnnxPattern()
{
	if (this->m_qjson_config.contains("model_info") == false)
	{
		return QString("KOKORO");
	}
	QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
	if (buf.contains("Sherpa-ONNX"))
	{
		buf = buf["Sherpa-ONNX"].toObject();
		if (buf.contains("pattern"))
		{
			return buf["pattern"].toString();
		}
		else
		{
			return QString("KOKORO");
		}
	}
	return QString();
}

QJsonObject ConfigManager::GetDisplayTextStyleJson()
{
	if(this->m_qjson_config.contains("model_info"))
	{
		QJsonObject buf = this->m_qjson_config.value("model_info").toObject();
		if (buf.contains("about_show_message"))
		{
			buf = buf["about_show_message"].toObject();
			return buf;
		}
	}
	return QJsonObject();
}

void ConfigManager::SetModelName(const QString& modleName)
{
	if (this->m_qjson_config.contains("model_name") == false)
		this->m_qjson_config.insert("model_name", modleName);
	else
		this->m_qjson_config["model_name"] = modleName;
}

void ConfigManager::SetRecorderButtonBkgColor(const int r, const int g, const int b)
{
    if (this->m_qjson_config.contains("recorder_btn_bkg_color") == false)
    {
        this->m_qjson_config.insert("recorder_btn_bkg_color", QJsonObject({
				{"red", r},
				{"green", g},
				{"blue", b}
            }));
        return;
    }
    else
    {
        if(this->m_qjson_config["recorder_btn_bkg_color"].isObject())
		{
			QJsonObject buf = this->m_qjson_config["recorder_btn_bkg_color"].toObject();
            if (buf.contains("red") && buf.contains("green") && buf.contains("blue"))
            {
				buf["red"] = r;
				buf["green"] = g;
				buf["blue"] = b;
				this->m_qjson_config["recorder_btn_bkg_color"] = buf;
            }
            else
            {
				this->m_qjson_config.insert("recorder_btn_bkg_color", QJsonObject({
					{"red", r},
					{"green", g},
					{"blue", b}
				}));
            }
		}
    }
}

void ConfigManager::SetUseCustomPathModel(bool useCustomPathModel)
{
    if(this->m_qjson_config.contains("model_info") == false)
		this->m_qjson_config.insert("model_info", QJsonObject());
	QJsonObject buf = this->m_qjson_config["model_info"].toObject();
	buf["use_custom_model"] = useCustomPathModel;
	this->m_qjson_config["model_info"] = buf;
}

void ConfigManager::SetCustomModelPath(const QString& customModelPath)
{
    if(this->m_qjson_config.contains("model_info") == false)
		this->m_qjson_config.insert("model_info", QJsonObject());
	QJsonObject buf = this->m_qjson_config["model_info"].toObject();
	buf["custom_model_path"] = customModelPath;
	this->m_qjson_config["model_info"] = buf;
}

void ConfigManager::SetUseCustomIcon(bool useCustomIcon)
{
    if(this->m_qjson_config.contains("icon_info") == false)
		this->m_qjson_config.insert("icon_info", QJsonObject());
	QJsonObject buf = this->m_qjson_config["icon_info"].toObject();
	buf["use_custom_icon"] = useCustomIcon;
	this->m_qjson_config["icon_info"] = buf;
    return;
}

void ConfigManager::SetCustomIconPath(const QString& customIconPath)
{
	if(this->m_qjson_config.contains("icon_info") == false)
		this->m_qjson_config.insert("icon_info", QJsonObject());
	QJsonObject buf = this->m_qjson_config["icon_info"].toObject();
	buf["custom_icon_path"] = customIconPath;
	this->m_qjson_config["icon_info"] = buf;
    return;
}

void ConfigManager::SetDefaultRequestType(const QString& defaultRequestType)
{
	if (this->m_qjson_config.contains("default_purpose_of_text") == false)
		this->m_qjson_config.insert("default_purpose_of_text", defaultRequestType);
	else
		this->m_qjson_config["default_purpose_of_text"] = defaultRequestType;
    return;
}

void ConfigManager::SetLanguage(QString& qstr_Language)
{
	if (this->m_qjson_config.contains("cpu_info") == false)
		this->m_qjson_config.insert("cpu_info", QJsonObject());
	QJsonObject buf = this->m_qjson_config["cpu_info"].toObject();
	buf["language"] = qstr_Language;
	this->m_qjson_config["cpu_info"] = buf;
    return;
}

void ConfigManager::SetCPUThread(int nThreadNum)
{
	if (this->m_qjson_config.contains("cpu_info") == false)
		this->m_qjson_config.insert("cpu_info", QJsonObject());
	QJsonObject buf = this->m_qjson_config["cpu_info"].toObject();
	buf["thread"] = nThreadNum < 0 ? 1 : nThreadNum;
	this->m_qjson_config["cpu_info"] = buf;
	return;
}

ConfigManager::ConfigManager() 
{
    QString exeDir = QCoreApplication::applicationDirPath();
    m_filePath = QDir(exeDir).filePath("config.base.json");
    m_exeDir = QDir::toNativeSeparators(QDir(exeDir).absolutePath());
    qDebug() << m_filePath << "\n" << m_exeDir << m_exeDir;

    QFile file(m_filePath);
    if (!file.open(QIODevice::ReadOnly)) 
    {
        //qWarning() << "Failed to open config.base.json for reading:" << m_filePath;
        return;
    }

    QByteArray raw = file.readAll();
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(raw, &err);
    if (err.error != QJsonParseError::NoError) 
    {
        //qWarning() << "JSON parse error:" << err.errorString();
        return;
    }

    this->m_qjson_config = doc.object();
}

void ConfigManager::SetMaxTextCTX(int nMaxTextCTX)
{
	if (this->m_qjson_config.contains("cpu_info") == false)
		this->m_qjson_config.insert("cpu_info", QJsonObject());
	QJsonObject buf = this->m_qjson_config["cpu_info"].toObject();
	buf["max_text_ctx"] = nMaxTextCTX <= 0 ? -1 : nMaxTextCTX;
	this->m_qjson_config["cpu_info"] = buf;
	return;
}

void ConfigManager::SetUseGPU(bool useGPU)
{
    if(this->m_qjson_config.contains("gpu_info") == false)
		this->m_qjson_config.insert("gpu_info", QJsonObject());
	QJsonObject buf = this->m_qjson_config["gpu_info"].toObject();
	buf["use_gpu"] = useGPU;
	this->m_qjson_config["gpu_info"] = buf;
}

void ConfigManager::SetGPUDevice(int gpuDevice)
{
	if(this->m_qjson_config.contains("gpu_info") == false)
		this->m_qjson_config.insert("gpu_info", QJsonObject());
	QJsonObject buf = this->m_qjson_config["gpu_info"].toObject();
	buf["gpu_device"] = gpuDevice;
	this->m_qjson_config["gpu_info"] = buf;
    return;
}

void ConfigManager::SetUseDeveloperPage(const bool useDeveloper)
{
	if (this->m_qjson_config.contains("show_debug_window") == false)
	{
		this->m_qjson_config.insert("developer_info", useDeveloper);
        return;
	}
	this->m_qjson_config["show_debug_window"] = useDeveloper;
    return;
}

void ConfigManager::SetUseSherpaOnnx(bool status)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("Sherpa-ONNX"))
		modelInfo["Sherpa-ONNX"] = QJsonObject();

	QJsonObject sherpa = modelInfo["Sherpa-ONNX"].toObject();
	sherpa["use"] = status;

	// 逐级回写
	modelInfo["Sherpa-ONNX"] = sherpa;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetUseGPT_SoVits(bool status)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("GPT-SoVITS"))
		modelInfo["GPT-SoVITS"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["GPT-SoVITS"].toObject();
	gpt_sovits["use"] = status;

	// 逐级回写
	modelInfo["GPT-SoVITS"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetCKPTFilePath(QString qstr_ckptFilePath)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("GPT-SoVITS"))
		modelInfo["GPT-SoVITS"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["GPT-SoVITS"].toObject();
	gpt_sovits["model_ckpt_file_path"] = qstr_ckptFilePath;
	
	// 逐级回写
	modelInfo["GPT-SoVITS"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetPTHFilePath(QString qstr_pthFilePath)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("GPT-SoVITS"))
		modelInfo["GPT-SoVITS"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["GPT-SoVITS"].toObject();
	gpt_sovits["model_pth_file_path"] = qstr_pthFilePath;

	// 逐级回写
	modelInfo["GPT-SoVITS"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetReferenceAudio(QString qstr_refAudioPath)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("GPT-SoVITS"))
		modelInfo["GPT-SoVITS"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["GPT-SoVITS"].toObject();
	gpt_sovits["model_ref_audio_file_path"] = qstr_refAudioPath;

	// 逐级回写
	modelInfo["GPT-SoVITS"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetRefAudioContentTextFilePath(QString qstr_txtFilePath)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("GPT-SoVITS"))
		modelInfo["GPT-SoVITS"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["GPT-SoVITS"].toObject();
	gpt_sovits["model_ref_audio_content_text_file_path"] = qstr_txtFilePath;

	// 逐级回写
	modelInfo["GPT-SoVITS"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetRefAudioContentLanguage(QString qstr_txtLanguage)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("GPT-SoVITS"))
		modelInfo["GPT-SoVITS"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["GPT-SoVITS"].toObject();
	gpt_sovits["model_ref_audio_content_language"] = qstr_txtLanguage;

	// 逐级回写
	modelInfo["GPT-SoVITS"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetTargetLanguage(QString qstr_targetLanguaget)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("GPT-SoVITS"))
		modelInfo["GPT-SoVITS"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["GPT-SoVITS"].toObject();
	gpt_sovits["model_target_language"] = qstr_targetLanguaget;

	// 逐级回写
	modelInfo["GPT-SoVITS"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetSherpaOnnxModelName(QString qstr_SherpaOnnxModelName)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("Sherpa-ONNX"))
		modelInfo["Sherpa-ONNX"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["Sherpa-ONNX"].toObject();
	gpt_sovits["model_name"] = qstr_SherpaOnnxModelName;

	// 逐级回写
	modelInfo["Sherpa-ONNX"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetSherapOnnxModelPath(QString qstr_SherpaOnnxModelPath)
{
	if (!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("Sherpa-ONNX"))
		modelInfo["Sherpa-ONNX"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["Sherpa-ONNX"].toObject();
	gpt_sovits["model_path"] = qstr_SherpaOnnxModelPath;

	// 逐级回写
	modelInfo["Sherpa-ONNX"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

void ConfigManager::SetSherpaOnnxPattern(QString qstr_SherpaOnnxPattern)
{
	if(!this->m_qjson_config.contains("model_info"))
		this->m_qjson_config["model_info"] = QJsonObject();

	QJsonObject modelInfo = this->m_qjson_config["model_info"].toObject();

	if (!modelInfo.contains("Sherpa-ONNX"))
		modelInfo["Sherpa-ONNX"] = QJsonObject();

	QJsonObject gpt_sovits = modelInfo["Sherpa-ONNX"].toObject();
	gpt_sovits["pattern"] = qstr_SherpaOnnxPattern;

	// 逐级回写
	modelInfo["Sherpa-ONNX"] = gpt_sovits;
	this->m_qjson_config["model_info"] = modelInfo;
	return;
}

ConfigManager::~ConfigManager()
{
    QMutexLocker locker(&m_mutex);

    QFile file(m_filePath);
    if (!file.open(QIODevice::WriteOnly)) 
    {
        //qWarning() << "Failed to open config.base.json for writing:" << m_filePath;
        return;
    }

    QJsonDocument doc(this->m_qjson_config);
    file.write(doc.toJson());
}