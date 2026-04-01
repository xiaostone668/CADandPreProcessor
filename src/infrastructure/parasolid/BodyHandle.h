#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <utility>

namespace cgp {

// 先用 stub 表示 Parasolid Body。接入 Parasolid 时替换为 PS_BODY*。
struct KernelBodyStub {
  std::uint64_t id = 0;
  std::string debugName;
};

class BodyHandle {
 public:
  BodyHandle() = default;
  explicit BodyHandle(std::unique_ptr<KernelBodyStub> body) : body_(std::move(body)) {}

  BodyHandle(BodyHandle&&) noexcept = default;
  BodyHandle& operator=(BodyHandle&&) noexcept = default;

  BodyHandle(const BodyHandle&) = delete;
  BodyHandle& operator=(const BodyHandle&) = delete;

  bool valid() const { return static_cast<bool>(body_); }
  std::uint64_t id() const { return body_ ? body_->id : 0; }
  const std::string& debugName() const {
    static const std::string kEmpty;
    return body_ ? body_->debugName : kEmpty;
  }

  // stub clone：复制一份新 body（接 Parasolid 时改为 PS_Copy/clone）
  BodyHandle Clone() const {
    if (!body_) return {};
    auto b = std::make_unique<KernelBodyStub>();
    b->id = body_->id;  // 真实内核应产生新句柄；这里只用于演示
    b->debugName = body_->debugName + "_clone";
    return BodyHandle(std::move(b));
  }

 private:
  std::unique_ptr<KernelBodyStub> body_;
};

}  // namespace cgp

