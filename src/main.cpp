#include "app/AppContext.h"
#include "app/commands/CreateBoxCommand.h"
#include "application/CommandManager.h"
#include "application/Threading/KernelDispatcher.h"

#include <iostream>
#include <memory>

int main() {
  using namespace cgp;

  KernelDispatcher kd;
  CommandManager cm(kd);
  AppContext ctx;

  {
    auto cmd = std::make_unique<CreateBoxCommand>(BoxParams{10, 20, 30}, "Box_A");
    auto r = cm.Execute(std::move(cmd), ctx);
    if (!r.ok()) {
      std::cerr << "Execute failed: " << r.message() << " (" << r.context() << ")\n";
      return 1;
    }
    std::cout << "State=" << (ctx.gsm.state() == GeometryState::Clean ? "Clean" : "Other") << "\n";
  }

  {
    auto r = cm.Undo(ctx);
    if (!r.ok()) {
      std::cout << "Undo failed (expected in some cases): " << r.message() << " (" << r.context() << ")\n";
    } else {
      std::cout << "Undo ok\n";
    }
  }

  {
    auto r = cm.Redo(ctx);
    if (!r.ok()) {
      std::cout << "Redo failed: " << r.message() << " (" << r.context() << ")\n";
    } else {
      std::cout << "Redo ok\n";
    }
  }

  // 演示失败：非法参数
  {
    auto cmd = std::make_unique<CreateBoxCommand>(BoxParams{-1, 1, 1}, "Bad_Box");
    auto r = cm.Execute(std::move(cmd), ctx);
    if (!r.ok()) {
      std::cout << "Expected failure: " << r.message() << " (" << r.context() << ")\n";
    }
  }

  return 0;
}

