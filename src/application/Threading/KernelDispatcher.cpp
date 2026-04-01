#include "application/Threading/KernelDispatcher.h"

namespace cgp {

KernelDispatcher::KernelDispatcher() : th_([this] { Run(); }) {}

KernelDispatcher::~KernelDispatcher() {
  {
    std::lock_guard<std::mutex> lock(mu_);
    stop_ = true;
  }
  cv_.notify_one();
  if (th_.joinable()) th_.join();
}

void KernelDispatcher::Run() {
  for (;;) {
    std::function<void()> job;
    {
      std::unique_lock<std::mutex> lock(mu_);
      cv_.wait(lock, [&] { return stop_ || !q_.empty(); });
      if (stop_ && q_.empty()) return;
      job = std::move(q_.front());
      q_.pop();
    }
    job();
  }
}

}  // namespace cgp

