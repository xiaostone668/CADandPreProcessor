#pragma once

#include "common/Result.h"
#include "domain/model/FeatureTree.h"
#include "infrastructure/parasolid/BodyHandle.h"

#include <optional>

namespace cgp {

enum class GeometryState { Clean, Dirty, Hybrid };

class GeometryStateManager {
 public:
  GeometryState state() const { return state_; }

  FeatureTree& featureTree() { return tree_; }
  const std::optional<BodyHandle>& dirtyBody() const { return dirtyCurrent_; }

  // 最小落地：只实现 Clean 的特征树驱动与 Dirty 的 current 持有
  void EnterRepairMode(BodyHandle imported);
  Result<BodyHandle> RebuildFromFeatureTree(GeometryKernelFacade& kernel);

 private:
  GeometryState state_ = GeometryState::Clean;
  FeatureTree tree_;
  std::optional<BodyHandle> dirtyCurrent_;
};

}  // namespace cgp

