#pragma once

#include "application/CommandManager.h"
#include "app/AppContext.h"
#include "domain/model/FeatureTree.h"

#include <optional>
#include <utility>

namespace cgp {

class CreateBoxCommand final : public Command {
 public:
  explicit CreateBoxCommand(BoxParams p, std::string name) : params_(p), name_(std::move(name)) {}

  std::string Description() const override { return "CreateBox"; }

  Result<void> Execute(AppContext& ctx) override {
    if (!createdId_) {
      createdId_ = ctx.gsm.featureTree().Add(std::make_unique<BoxFeature>(params_, name_));
    } else {
      // Redo 时复用同一个 id 的语义更复杂；骨架阶段简化为“再创建一个”。
      createdId_ = ctx.gsm.featureTree().Add(std::make_unique<BoxFeature>(params_, name_));
    }
    auto r = ctx.gsm.RebuildFromFeatureTree(ctx.kernel);
    if (!r.ok()) return Result<void>::Fail(r.code(), r.message(), r.context(), r.suggestions());
    return Result<void>::Ok();
  }

  Result<void> Undo(AppContext& ctx) override {
    if (!createdId_) {
      return Result<void>::Fail(ErrorCode::UserError, "没有可撤销的创建记录", "CreateBoxCommand::Undo");
    }
    auto rr = ctx.gsm.featureTree().Remove(*createdId_);
    if (!rr.ok()) return rr;
    // 撤销后仍然重建一次（可能为空树，按当前实现会返回 UserError）
    auto r = ctx.gsm.RebuildFromFeatureTree(ctx.kernel);
    if (!r.ok()) {
      // 如果撤销导致树为空，这里认为是“可接受状态”，把状态留在 Clean
      if (r.code() == ErrorCode::UserError) return Result<void>::Ok();
      return Result<void>::Fail(r.code(), r.message(), r.context(), r.suggestions());
    }
    return Result<void>::Ok();
  }

 private:
  BoxParams params_;
  std::string name_;
  std::optional<FeatureId> createdId_;
};

}  // namespace cgp

