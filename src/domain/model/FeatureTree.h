#pragma once

#include "common/Result.h"
#include "infrastructure/parasolid/BodyHandle.h"
#include "infrastructure/parasolid/GeometryKernelFacade.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace cgp {

using FeatureId = std::string;

enum class FeatureType { Box };

struct ComputeContext {
  GeometryKernelFacade* kernel = nullptr;
};

class ParaFeature {
 public:
  virtual ~ParaFeature() = default;
  virtual FeatureType Type() const = 0;
  virtual std::string DisplayName() const = 0;
  virtual Result<BodyHandle> Compute(const ComputeContext& ctx) = 0;
};

class BoxFeature final : public ParaFeature {
 public:
  explicit BoxFeature(BoxParams p, std::string name) : params_(p), name_(std::move(name)) {}
  FeatureType Type() const override { return FeatureType::Box; }
  std::string DisplayName() const override { return name_; }
  Result<BodyHandle> Compute(const ComputeContext& ctx) override;

  const BoxParams& params() const { return params_; }
  void set_params(const BoxParams& p) { params_ = p; }

 private:
  BoxParams params_;
  std::string name_;
};

struct FeatureNode {
  FeatureId id;
  std::unique_ptr<ParaFeature> feature;
  BodyHandle cachedBody;
};

class FeatureTree {
 public:
  FeatureId Add(std::unique_ptr<ParaFeature> feature);
  Result<void> Remove(const FeatureId& id);

  // 当前骨架只支持 BoxFeature 的参数更新；后续可泛化 ParamMap
  Result<void> SetBoxParams(const FeatureId& id, const BoxParams& p);

  Result<BodyHandle> RebuildAll(const ComputeContext& ctx);

  bool Contains(const FeatureId& id) const { return nodes_.find(id) != nodes_.end(); }

 private:
  std::vector<FeatureId> order_;
  std::unordered_map<FeatureId, FeatureNode> nodes_;
  std::uint64_t nextId_ = 1;
};

}  // namespace cgp

