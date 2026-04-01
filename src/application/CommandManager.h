#pragma once

#include "application/Threading/KernelDispatcher.h"
#include "common/Result.h"

#include <memory>
#include <string>
#include <vector>

namespace cgp {

class AppContext;

class Command {
 public:
  virtual ~Command() = default;
  virtual std::string Description() const = 0;
  virtual Result<void> Execute(AppContext& ctx) = 0;
  virtual Result<void> Undo(AppContext& ctx) = 0;
  virtual Result<void> Redo(AppContext& ctx) { return Execute(ctx); }
};

class CommandManager {
 public:
  explicit CommandManager(KernelDispatcher& kd) : kd_(kd) {}

  Result<void> Execute(std::unique_ptr<Command> cmd, AppContext& ctx);
  Result<void> Undo(AppContext& ctx);
  Result<void> Redo(AppContext& ctx);

 private:
  KernelDispatcher& kd_;
  std::vector<std::unique_ptr<Command>> undo_;
  std::vector<std::unique_ptr<Command>> redo_;
};

}  // namespace cgp

