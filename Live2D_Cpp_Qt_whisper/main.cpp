#include "Live2D_Cpp_Qt_whisper.h"
#include "Client.h"
#include "QAppWhisper.h"
#include "ConfigManager.h"

int __cdecl MyReportHook(int reportType, char* msg, int* retVal)
{
    // 只要是 _CRT_ASSERT 就立即断点
    if (reportType == _CRT_ASSERT)
    {
        __debugbreak();          // 调试器立刻中断
        *retVal = 1;             // 告诉 CRT “已处理”
        return TRUE;             // 不再弹窗
    }
    return FALSE;                // 其他报告走默认流程
}

int main(int argc, char* argv[])
{
    //_CrtSetReportHook(MyReportHook);   // 安装钩子
    //// 打开全检查标志
    //_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_CHECK_ALWAYS_DF);
    // 让工作目录 = exe 所在目录
    QString exeDir = QCoreApplication::applicationDirPath();
    QDir::setCurrent(exeDir);

    ConfigManager::instance();

    QApplication a(argc, argv);
    WhisperClient w;
    w.UseUI(false);
    w.CreateMenu();
    return a.exec();
}