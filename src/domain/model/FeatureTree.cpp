#include "domain/model/FeatureTree.h"

namespace cgp {

Result<BodyHandle> BoxFeature::Compute(const ComputeContext& ctx) {
  if (!ctx.kernel) {
    return Result<BodyHandle>::Fail(ErrorCode::FatalKernelError, "KernelFacade 未注入", "BoxFeature::Compute");
  }
  return ctx.kernel->MakeBox(params_, name_);
}

FeatureId FeatureTree::Add(std::unique_ptr<ParaFeature> feature) {
  FeatureId id = "f" + std::to_string(nextId_++);
  FeatureNode n;
  n.id = id;
  n.feature = std::move(feature);
  nodes_.emplace(id, std::move(n));
  order_.push_back(id);
  return id;
}

Result<void> FeatureTree::Remove(const FeatureId& id) {
  auto it = nodes_.find(id);
  if (it == nodes_.end()) {
    return Result<void>::Fail(ErrorCode::UserError, "Feature 不存在: " + id, "FeatureTree::Remove");
  }
  nodes_.erase(it);
  for (auto oit = order_.begin(); oit != order_.end(); ++oit) {
    if (*oit == id) {
      order_.erase(oit);
      break;
    }
  }
  return Result<void>::Ok();
}

Result<void> FeatureTree::SetBoxParams(const FeatureId& id, const BoxParams& p) {
  auto it = nodes_.find(id);
  if (it == nodes_.end()) {
    return Result<void>::Fail(ErrorCode::UserError, "Feature 不存在: " + id, "FeatureTree::SetBoxParams");
  }
  auto* box = dynamic_cast<BoxFeature*>(it->second.feature.get());
  if (!box) {
    return Result<void>::Fail(ErrorCode::UserError, "目标 Feature 不是 BoxFeature: " + id,
                              "FeatureTree::SetBoxParams");
  }
  box->set_params(p);
  return Result<void>::Ok();
}

Result<BodyHandle> FeatureTree::RebuildAll(const ComputeContext& ctx) {
  BodyHandle last;
  for (const auto& id : order_) {
    auto it = nodes_.find(id);
    if (it == nodes_.end()) continue;
    auto& node = it->second;
    auto r = node.feature->Compute(ctx);
    if (!r.ok()) return r;
    node.cachedBody = std::move(r.value());
    last = node.cachedBody.Clone();
  }
  if (!last.valid()) {
    return Result<BodyHandle>::Fail(ErrorCode::UserError, "FeatureTree 为空", "FeatureTree::RebuildAll");
  }
  return Result<BodyHandle>::Ok(std::move(last));
}

}  // namespace cgp

