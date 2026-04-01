#pragma once

#include "common/Result.h"
#include "infrastructure/parasolid/BodyHandle.h"

#include <atomic>
#include <cstdint>
#include <string>

namespace cgp {

struct BoxParams {
  double w = 1, h = 1, d = 1;
};

class GeometryKernelFacade {
 public:
  GeometryKernelFacade() = default;

  Result<BodyHandle> MakeBox(const BoxParams& p, const std::string& debugName);

 private:
  std::atomic<std::uint64_t> nextId_{1};
};

}  // namespace cgp

