#include "application/CommandManager.h"

#include "app/AppContext.h"

namespace cgp {

Result<void> CommandManager::Execute(std::unique_ptr<Command> cmd, AppContext& ctx) {
  auto fut = kd_.Invoke([&ctx, c = cmd.get()] { return c->Execute(ctx); });
  auto r = fut.get();
  if (!r.ok()) return r;
  undo_.push_back(std::move(cmd));
  redo_.clear();
  return Result<void>::Ok();
}

Result<void> CommandManager::Undo(AppContext& ctx) {
  if (undo_.empty()) return Result<void>::Fail(ErrorCode::UserError, "没有可撤销的命令", "CommandManager::Undo");
  auto cmd = std::move(undo_.back());
  undo_.pop_back();
  auto fut = kd_.Invoke([&ctx, c = cmd.get()] { return c->Undo(ctx); });
  auto r = fut.get();
  if (!r.ok()) return r;
  redo_.push_back(std::move(cmd));
  return Result<void>::Ok();
}

Result<void> CommandManager::Redo(AppContext& ctx) {
  if (redo_.empty()) return Result<void>::Fail(ErrorCode::UserError, "没有可重做的命令", "CommandManager::Redo");
  auto cmd = std::move(redo_.back());
  redo_.pop_back();
  auto fut = kd_.Invoke([&ctx, c = cmd.get()] { return c->Redo(ctx); });
  auto r = fut.get();
  if (!r.ok()) return r;
  undo_.push_back(std::move(cmd));
  return Result<void>::Ok();
}

}  // namespace cgp

