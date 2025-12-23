/**
 * @file ThreadPool.hpp
 * @brief High-performance worker pool for executing agent tasks concurrently.
 */

#ifndef SYNAPSE_THREAD_POOL_HPP
#define SYNAPSE_THREAD_POOL_HPP

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

namespace Synapse {

    class ThreadPool {
    public:
        // Constructor: Launches worker threads
        // num_threads: 0 means auto-detect CPU cores
        explicit ThreadPool(size_t num_threads = 0);

        // Destructor: Joins all threads
        ~ThreadPool();

        // Add a task to the queue (Thread-safe)
        void enqueue(std::function<void()> task);

        // Stop processing new tasks
        void shutdown();

        // Get active worker count
        size_t get_worker_count() const { return workers.size(); }

    private:
        // The worker loop function
        void worker_loop();

        std::vector<std::thread> workers;            // The workforce
        std::queue<std::function<void()>> tasks;     // The job queue
        
        std::mutex queue_mutex;                      // Lock for the queue
        std::condition_variable condition;           // To wake up workers
        std::atomic<bool> stop_flag;                 // Kill switch
    };

} // namespace Synapse

#endif // SYNAPSE_THREAD_POOL_HPP