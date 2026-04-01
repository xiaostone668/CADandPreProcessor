#pragma once

#include "domain/state/GeometryStateManager.h"
#include "infrastructure/parasolid/GeometryKernelFacade.h"

namespace cgp {

struct AppContext {
  GeometryKernelFacade kernel;
  GeometryStateManager gsm;
};

}  // namespace cgp

