#include "Generic/ThreadPool.h"

ThreadPool::ThreadPool(size_t threads, std::function<void()> onStart, std::function<void()> onEnd)
    : m_onStart(onStart), m_onEnd(onEnd), m_stop(false) 
{
    for (size_t i = 0; i < threads; ++i) 
    {
        CreateWorker();
    }
}

ThreadPool::~ThreadPool() 
{
    m_stop = true;
    m_condition.notify_all();
    for (auto& worker : m_workers) 
    {
        if (worker.joinable()) 
        {
            worker.join();
        }
    }
}

void ThreadPool::CreateWorker() 
{
    m_workers.emplace_back([this] 
    {
        if (m_onStart) m_onStart();
        while (true) 
        {
            Task task;
            {
                std::unique_lock<std::mutex> lock(m_queueMtx);
                m_condition.wait(lock, [this] { return m_stop || !m_tasks.empty(); });
                if (m_stop && m_tasks.empty()) break;
                task = std::move(m_tasks.front());
                m_tasks.pop();
            }
            task();
        }
        if (m_onEnd) m_onEnd();
    });
}

bool ThreadPool::Enqueue(Task task, size_t maxQueueSize) 
{
    std::unique_lock<std::mutex> lock(m_queueMtx);
    if (m_tasks.size() >= maxQueueSize) 
    {
        return false;
    }
    m_tasks.push(std::move(task));
    m_condition.notify_one();
    return true;
}

size_t ThreadPool::GetQueueSize() 
{
    std::lock_guard<std::mutex> lock(m_queueMtx);
    return m_tasks.size();
}