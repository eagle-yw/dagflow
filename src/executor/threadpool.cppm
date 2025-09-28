export module dagflow:executor.threadpool;

import :common.types;

import std;

namespace dagflow {

export class ThreadPool {
public:
  ThreadPool() : stop_flag_(false) {}
  ThreadPool(const ThreadPool &) = delete;
  ThreadPool &operator=(const ThreadPool &) = delete;

  ThreadPool(ThreadPool &&other) noexcept
      : workers_(std::move(other.workers_)), tasks_(std::move(other.tasks_)),
        stop_flag_(other.stop_flag_.load()) {
    // mutex_ 和 cv_ 无法移动，但可以默认构造（安全）
    // other 对象在移动后不应再被使用，所以其 mutex/cv 不再需要
    other.stop_flag_ = true; // 确保 other 不再运行
  }
  ThreadPool &operator=(ThreadPool &&other) noexcept {
    if (this != &other) {
      stop(); // 安全清理当前资源

      workers_ = std::move(other.workers_);
      tasks_ = std::move(other.tasks_);
      stop_flag_.store(other.stop_flag_.load());

      other.stop_flag_ = true;
    }
    return *this;
  }
  ~ThreadPool() { stop(); }

  void start(Size n) {
    for (Size i = 0; i < n; i++) {
      workers_.emplace_back([this]() { this->workerLoop(); });
    }
  }

  void submit(std::function<void()> fn) {
    {
      std::unique_lock lock(mutex_);
      tasks_.push(std::move(fn));
    }
    cv_.notify_one();
  }

  void stop() {
    {
      std::unique_lock lock(mutex_);
      stop_flag_ = true;
    }
    cv_.notify_all();

    for (auto &t : workers_) {
      if (t.joinable())
        t.join();
    }
    workers_.clear();
  }

private:
  void workerLoop() {
    while (true) {
      std::function<void()> task;
      {
        std::unique_lock lock(mutex_);
        cv_.wait(lock, [this]() { return stop_flag_ || !tasks_.empty(); });

        if (stop_flag_ && tasks_.empty())
          return;

        task = std::move(tasks_.front());
        tasks_.pop();
      }
      task(); // 执行任务
    }
  }

  std::vector<std::thread> workers_;
  std::queue<std::function<void()>> tasks_;
  std::mutex mutex_;
  std::condition_variable cv_;
  std::atomic<bool> stop_flag_;
};

} // namespace dagflow