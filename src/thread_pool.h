#ifndef SEARCH_ENGINE_THREAD_POOL_H_
#define SEARCH_ENGINE_THREAD_POOL_H_

#include <condition_variable>
#include <cstddef>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

#include "httplib.h"

namespace search_engine {

class ThreadPool : public httplib::TaskQueue {
 public:
  ThreadPool(std::size_t num_threads, std::size_t capacity);
  ~ThreadPool() override;

  bool enqueue(std::function<void()> fn) override;
  void shutdown() override;

  std::future<void> Submit(std::function<void()> task);

 private:
  void WorkerLoop();

  std::vector<std::jthread> workers_;
  std::queue<std::function<void()>> tasks_;
  std::mutex mutex_;
  std::condition_variable cv_;
  std::size_t capacity_;
  bool stopping_ = false;
};

}

#endif
