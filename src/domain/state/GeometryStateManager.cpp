#include "domain/state/GeometryStateManager.h"

namespace cgp {

void GeometryStateManager::EnterRepairMode(BodyHandle imported) {
  dirtyCurrent_ = std::move(imported);
  state_ = GeometryState::Dirty;
}

Result<BodyHandle> GeometryStateManager::RebuildFromFeatureTree(GeometryKernelFacade& kernel) {
  ComputeContext ctx;
  ctx.kernel = &kernel;
  auto r = tree_.RebuildAll(ctx);
  if (!r.ok()) return r;
  state_ = GeometryState::Clean;
  return r;
}

}  // namespace cgp

