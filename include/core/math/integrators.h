#pragma once

#include "core/math/vec2.h"

#include <concepts>

namespace core::math {

// Kinematic state type
struct State
{
  Vec2 pos;
  Vec2 vel;
};

// C++20 concept enforcing the signature: Vec2 accel(const State&, double t)
template <typename F>
concept Acceleration = requires(F &func, const State &state, double t) {
  { func(state, t) } -> std::same_as<Vec2>;
};

// Explicit (Forward) Euler
template <Acceleration A>
[[nodiscard]] constexpr State
explicitEulerStep(const State &state, double t, double dt,
                  A &&accelFunc) noexcept(noexcept(accelFunc(state, t)))
{
  const Vec2 accel = accelFunc(state, t);
  const Vec2 nextPos = state.pos + state.vel * dt;
  const Vec2 nextVel = state.vel + accel * dt;
  return State{.pos = nextPos, .vel = nextVel};
}

// Semi-Implicit (Symplectic) Euler
template <Acceleration A>
[[nodiscard]] constexpr State
symplecticEulerStep(const State &state, double t, double dt,
                    A &&accelFunc) noexcept(noexcept(accelFunc(state, t)))
{

  // Acceleration as a callable
  const Vec2 accel = accelFunc(state, t);
  // Update the new velocity and use it to update position
  const Vec2 nextVel = state.vel + accel * dt;
  const Vec2 nextPos = state.pos + nextVel * dt;
  // Return next position and new velocity
  return State{.pos = nextPos, .vel = nextVel};
}

// Velocity Verlet
template <Acceleration A>
[[nodiscard]] constexpr State
velocityVerletStep(const State &state, double t, double dt,
                   A &&accelFunc) noexcept(noexcept(accelFunc(state, t)))
{
  const double halfDt = 0.5 * dt;
  // Compute initial acceleration and update position
  const Vec2 accelInit = accelFunc(state, t);
  const Vec2 nextPos = state.pos + state.vel * dt + accelInit * (halfDt * dt);
  // Construct an intermediate predicted state to evaluate acceleration
  const State predicted = {.pos = nextPos, .vel = state.vel + accelInit * dt};
  // Compute new acceleration a(t + dt) at the updated position
  const Vec2 accel = accelFunc(predicted, t + dt);
  // Update velocity using the average of the initial and new accelerations
  const Vec2 nextVel = state.vel + (accelInit + accel) * halfDt;
  // Return next position and new velocity
  return State{.pos = nextPos, .vel = nextVel};
}

// Classical RK4
template <Acceleration A>
[[nodiscard]] constexpr State
rk4Step(const State &state, double t, double dt,
        A &&accelFunc) noexcept(noexcept(accelFunc(state, t)))
{
  const double halfDt = 0.5 * dt;

  // Stage 1: beginning of interval (t)
  const Vec2 v1 = state.vel;
  const Vec2 a1 = accelFunc(state, t);

  // Stage 2: midpoint using k1 (t + dt/2)
  const State s2{.pos = state.pos + v1 * halfDt,
                 .vel = state.vel + a1 * halfDt};
  const Vec2 v2 = s2.vel;
  const Vec2 a2 = accelFunc(s2, t + halfDt);

  // Stage 3: midpoint using k2 (t + dt/2)
  const State s3{.pos = state.pos + v2 * halfDt,
                 .vel = state.vel + a2 * halfDt};
  const Vec2 v3 = s3.vel;
  const Vec2 a3 = accelFunc(s3, t + halfDt);

  // Stage 4: end of interval using k3 (t + dt)
  const State s4{.pos = state.pos + v3 * dt, .vel = state.vel + a3 * dt};
  const Vec2 v4 = s4.vel;
  const Vec2 a4 = accelFunc(s4, t + dt);

  // Simpson's rule weighted average: 1/6 * (k1 + 2*k2 + 2*k3 + k4)
  const double sixthDt = dt / 6.0;
  return State{
      .pos = state.pos + (v1 + (v2 + v3) * 2.0 + v4) * sixthDt,
      .vel = state.vel + (a1 + (a2 + a3) * 2.0 + a4) * sixthDt,
  };
}
} // namespace core::math
