#pragma once
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

class ThreadPool 
{
public:
    using Task = std::function<void()>;

    ThreadPool(size_t threads, std::function<void()> onStart = nullptr, std::function<void()> onEnd = nullptr);
    ~ThreadPool();

    bool Enqueue(Task task, size_t maxQueueSize);
    size_t GetQueueSize();

private:
    void CreateWorker();

    std::vector<std::thread> m_workers;
    std::queue<Task> m_tasks;
    std::mutex m_queueMtx;
    std::condition_variable m_condition;
    
    std::function<void()> m_onStart;
    std::function<void()> m_onEnd;
    std::atomic<bool> m_stop;
};