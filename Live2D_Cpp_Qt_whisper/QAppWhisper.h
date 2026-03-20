/*
*
* ********  WhisperEngine            ********
* ********  By Ciallo                ********
* ********  2025/11/23               ********
* ********  V1.0                     ********
* ********  https://wang-sz.cn       ********
* * Github:https://github.com/WinterShadowy *
*
*/

#pragma once

#include <string>
#include <vector>
#include <functional>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <whisper.h>

class WhisperEngine {
public:
    // 单例访问
    static WhisperEngine& instance();

    // 禁用拷贝/移动
    WhisperEngine(const WhisperEngine&) = delete;
    WhisperEngine& operator=(const WhisperEngine&) = delete;
    WhisperEngine(WhisperEngine&&) = delete;
    WhisperEngine& operator=(WhisperEngine&&) = delete;

    // 异步初始化模型：立即返回，加载在后台线程执行
    // model_path: 模型文件路径（例如 "ggml-whisper-large.bin"）
    void InitializeAsync(const std::string& model_path);

    // 查询状态
    bool IsInitializing() const;
    bool IsInitialized() const;
    bool InitSucceeded() const;
    void SetNumThreads(unsigned int n);
    void SetGpuLayers(int n);
    void SetUseMmap(bool v);
    // 同步转写（阻塞当前线程）
    // waitInitMs: 若模型未就绪，等待最多 waitInitMs 毫秒（0 表示不等待）
    // 返回值：识别文本或以 "[Error]" 开头的错误信息
    std::string TranscribeFromWav(const std::string& wav_path, int waitInitMs = 0);

    // 异步转写：识别在后台线程执行，回调在后台线程调用（若需要在 UI 线程处理结果，请在回调内转发）
    // callback 参数类型为 void(const std::string& result)
    void TranscribeAsync(const std::string& wav_path, std::function<void(std::string)> callback);

    // 停止/释放模型（再次调用 initializeAsync 可以重新加载）
    void Shutdown();

    ~WhisperEngine();

private:
    WhisperEngine();

    // 后台初始化线程入口
    void initThreadFunc_v_1_1(const std::string model_path);
    void initThreadFunc_v_1_2(const std::string model_path);
    void initThreadFunc_v_1_3(const std::string model_path);

    void initThreadFunc_v_1_4(const std::string model_path);

    // 内部用于转写的工作函数，假定模型已加载且调用方已加锁或序列化
    std::string doTranscribe_v_1_1(const std::string& wav_path);
private:
    // whisper 上下文
    whisper_context* m_ctx = nullptr;

    unsigned int m_n_threads = 0;    // 0 表示使用 hardware_concurrency()
    int m_n_gpu_layers = -1;         // -1 表示使用默认/不启用 GPU（或自动选择）
    bool m_use_mmap = false;
    // 初始化状态
    std::atomic<bool> m_initializing{ false };
    std::atomic<bool> m_initialized{ false };
    std::atomic<bool> m_init_success{ false };

    // 互斥与条件变量：用于等待初始化完成
    std::mutex m_init_mutex;
    std::condition_variable m_init_cv;

    // 用于序列化对 whisper_full 的调用
    std::mutex m_whisper_call_mutex;

    // 后台初始化线程（持有 thread 对象以便 join）
    std::thread m_init_thread;

    // 若使用 transcribeAsync，可用线程池或单后台线程来执行任务；此示例用 std::thread 每个任务一个线程
};
