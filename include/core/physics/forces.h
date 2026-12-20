#pragma once

#include "core/physics/particle.h"

namespace core::physics {
// Uniform gravity
[[nodiscard]] constexpr core::math::Vec2 gravityForce(const Particle &p,
                                                      double g)
{
  // F = mg
  return {0.0, -p.mass * g};
}

[[nodiscard]] constexpr double gravityPotential(const Particle &p, double g)
{
  return p.mass * g * p.state.pos.y;
}

// Hooke's law
[[nodiscard]] constexpr core::math::Vec2
springForce(const Particle &p, const core::math::Vec2 &anchor, double k)
{
  return -k * (p.state.pos - anchor);
}

[[nodiscard]] constexpr double
springPotential(const Particle &p, const core::math::Vec2 &anchor, double k)
{
  return 0.5 * k * (p.state.pos - anchor).lengthSquared();
}

// Dissipative forces
[[nodiscard]] constexpr core::math::Vec2 linearDamping(const Particle &p,
                                                       double b)
{
  return -b * p.state.vel;
}

[[nodiscard]] inline core::math::Vec2 quadraticDrag(const Particle &p, double c)
{
  return -c * p.state.vel.length() * p.state.vel;
}

} // namespace core::physics
