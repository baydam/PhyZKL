#pragma once

#include <algorithm>

namespace visualizer {
// Fixed timestep accumulator for physics simulation
struct FixedTimestep
{
  double dt = 1.0 / 120.0;
  double accumulator = 0.0;

  template <typename S>
  void advance(double frameTime, S &&stepFunc)
  {
    if (dt <= 0.0) return;

    // Limit accumulated frame time after stalls or window dragging.
    accumulator += std::clamp(frameTime, 0.0, 0.1);

    while (accumulator >= dt) {
      stepFunc(dt);
      accumulator -= dt;
    }
  }

  void reset() noexcept { accumulator = 0.0; }
};
} // namespace visualizer
