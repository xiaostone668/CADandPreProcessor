#include "infrastructure/parasolid/GeometryKernelFacade.h"

namespace cgp {

Result<BodyHandle> GeometryKernelFacade::MakeBox(const BoxParams& p, const std::string& debugName) {
  if (p.w <= 0 || p.h <= 0 || p.d <= 0) {
    return Result<BodyHandle>::Fail(ErrorCode::UserError, "Box 尺寸必须为正数", "MakeBox");
  }
  auto b = std::make_unique<KernelBodyStub>();
  b->id = nextId_.fetch_add(1);
  b->debugName = debugName;
  return Result<BodyHandle>::Ok(BodyHandle(std::move(b)));
}

}  // namespace cgp

