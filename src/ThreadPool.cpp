#include "ThreadPool.hpp"
#include <iostream>

namespace Synapse {

    ThreadPool::ThreadPool(size_t num_threads) : stop_flag(false) {
        // Auto-detect cores if 0 passed
        if (num_threads == 0) {
            num_threads = std::thread::hardware_concurrency();
            // Fallback if detection fails
            if (num_threads == 0) num_threads = 4; 
        }

        std::cout << "[POOL] Launching " << num_threads << " worker threads..." << std::endl;

        workers.reserve(num_threads);
        for (size_t i = 0; i < num_threads; ++i) {
            workers.emplace_back(&ThreadPool::worker_loop, this);
        }
    }

    ThreadPool::~ThreadPool() {
        shutdown();
    }

    void ThreadPool::enqueue(std::function<void()> task) {
        {
            // Lock the queue to add task safely
            std::unique_lock<std::mutex> lock(queue_mutex);
            if (stop_flag) {
                // Do not allow new tasks if stopping
                return;
            }
            tasks.push(std::move(task));
        }
        // Wake up ONE worker to handle this task
        condition.notify_one();
    }

    void ThreadPool::worker_loop() {
        while (true) {
            std::function<void()> task;

            {
                // Wait until there is a task or stop signal
                std::unique_lock<std::mutex> lock(queue_mutex);
                
                condition.wait(lock, [this] {
                    return stop_flag || !tasks.empty();
                });

                if (stop_flag && tasks.empty()) {
                    return; // Exit the thread
                }

                // Get the task
                task = std::move(tasks.front());
                tasks.pop();
            }

            // Execute the task outside the lock (Crucial for performance!)
            task();
        }
    }

    void ThreadPool::shutdown() {
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            if (stop_flag) return; // Already stopped
            stop_flag = true;
        }
        
        // Wake up ALL workers so they can exit
        condition.notify_all();

        for (std::thread &worker : workers) {
            if (worker.joinable()) {
                worker.join();
            }
        }
        std::cout << "[POOL] All workers stopped." << std::endl;
    }

} // namespace Synapse