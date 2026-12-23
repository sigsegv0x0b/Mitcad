// SPDX-License-Identifier: MIT
#include "bridge/free_curves.hpp"

#include <vector>

#include "bridge/sweeps.hpp"
#include "mitcad/geometry/free_curves.hpp"
#include "mitcad-ffi-wasm/src/kernel/free_curves.rs.h"

namespace mitcad::bridge {

std::shared_ptr<geometry::Shape> free_curves(rust::Slice<const SweepCurve> curves) {
  std::vector<geometry::ModelCurve> model;
  model.reserve(curves.size());
  for (const SweepCurve& curve : curves) {
    model.push_back(path_curve_of(curve).curve);
  }
  return geometry::free_curves(model);
}

} // namespace mitcad::bridge
