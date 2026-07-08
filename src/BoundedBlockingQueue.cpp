#include "cpp_logger/BoundedBlockingQueue.hpp"
#include <utility>

namespace cpp_logger {

BoundedBlockingQueue::BoundedBlockingQueue(size_t capacity)
    : capacity_(capacity), stopped_(false) {}

void BoundedBlockingQueue::push(LogRecord record) {
    std::unique_lock<std::mutex> lock(mutex_);
    cond_full_.wait(lock, [this]() { return queue_.size() < capacity_ || stopped_; });
    if (!stopped_) {
        queue_.push(std::move(record));
        cond_empty_.notify_one();
    }
}

bool BoundedBlockingQueue::pop(LogRecord& record) {
    std::unique_lock<std::mutex> lock(mutex_);
    cond_empty_.wait(lock, [this]() { return !queue_.empty() || stopped_; });
    if (queue_.empty()) {
        return false;  // stopped
    }
    record = std::move(queue_.front());
    queue_.pop();
    cond_full_.notify_one();
    return true;
}

bool BoundedBlockingQueue::try_push(LogRecord record) {
    std::unique_lock<std::mutex> lock(mutex_);
    if (queue_.size() >= capacity_ || stopped_) {
        return false;
    }
    queue_.push(std::move(record));
    cond_empty_.notify_one();
    return true;
}

void BoundedBlockingQueue::stop() {
    {
        std::unique_lock<std::mutex> lock(mutex_);
        stopped_ = true;
    }
    cond_empty_.notify_all();
    cond_full_.notify_all();
}

bool BoundedBlockingQueue::is_stopped() const {
    std::unique_lock<std::mutex> lock(mutex_);
    return stopped_;
}

size_t BoundedBlockingQueue::size() const {
    std::unique_lock<std::mutex> lock(mutex_);
    return queue_.size();
}

}  // namespace cpp_logger

