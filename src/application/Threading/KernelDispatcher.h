#pragma once

#include <condition_variable>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>

namespace cgp {

class KernelDispatcher {
 public:
  KernelDispatcher();
  ~KernelDispatcher();

  KernelDispatcher(const KernelDispatcher&) = delete;
  KernelDispatcher& operator=(const KernelDispatcher&) = delete;

  template <typename Fn>
  auto Invoke(Fn&& fn) -> std::future<decltype(fn())> {
    using R = decltype(fn());
    auto task = std::make_shared<std::packaged_task<R()>>(std::forward<Fn>(fn));
    auto fut = task->get_future();
    {
      std::lock_guard<std::mutex> lock(mu_);
      q_.push([task]() mutable { (*task)(); });
    }
    cv_.notify_one();
    return fut;
  }

 private:
  void Run();

  std::mutex mu_;
  std::condition_variable cv_;
  std::queue<std::function<void()>> q_;
  bool stop_ = false;
  std::thread th_;
};

}  // namespace cgp

