#pragma once

#include "core/math/integrators.h"

namespace core::physics {
struct Particle
{
  core::math::State state;
  double mass = 1.0;

  [[nodiscard]] constexpr double invMass() const noexcept
  {
    return mass > 0.0 ? 1.0 / mass : 0.0;
  };
  // K = 1/2 * m * ||v||^2
  [[nodiscard]] constexpr double kineticEnergy() const noexcept
  {
    return 0.5 * mass * state.vel.lengthSquared();
  }
};
} // namespace core::physics
