#pragma once

#include "log_record.hpp"
#include <queue>
#include <condition_variable>
#include <mutex>

namespace cpp_logger {

class BoundedBlockingQueue {
public:
    explicit BoundedBlockingQueue(size_t capacity);
    ~BoundedBlockingQueue() = default;

    // Blocking push: waits if queue is full
    void push(LogRecord record);

    // Blocking pop: waits if queue is empty
    bool pop(LogRecord& record);

    // Non-blocking push: returns false if queue is full
    bool try_push(LogRecord record);

    // Signal shutdown and unblock waiting threads
    void stop();

    // Query if queue has been stopped
    bool is_stopped() const;

    // Get current size
    size_t size() const;

private:
    std::queue<LogRecord> queue_;
    size_t capacity_;
    bool stopped_;
    mutable std::mutex mutex_;
    std::condition_variable cond_full_;
    std::condition_variable cond_empty_;
};

}  // namespace cpp_logger    