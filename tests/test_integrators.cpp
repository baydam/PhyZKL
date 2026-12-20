#include "core/math/integrators.h"
#include "core/math/vec2.h"
#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <cmath>

using Catch::Matchers::WithinAbs;
using core::math::explicitEulerStep;
using core::math::rungeKutta4Step;
using core::math::State;
using core::math::symplecticEulerStep;
using core::math::Vec2;
using core::math::velocityVerletStep;

TEST_CASE("Constant acceleration", "[math][integrators]")
{
  const double g = 9.81;
  const double dt = 0.25;
  const int steps = 40;
  const double t = steps * dt;

  const State init{.pos = Vec2(0.0, 0.0), .vel = Vec2(15.0, 20.0)};

  const double posX = init.pos.x + init.vel.x * t;
  const double posY = init.pos.y + init.vel.y * t - 0.5 * g * t * t;
  const double velX = init.vel.x;
  const double velY = init.vel.y - g * t;

  auto gravity = [g](const State &, double) -> Vec2 { return {0.0, -g}; };

  SECTION("Explicit Euler")
  {
    State s = init;
    for (int i = 0; i < steps; i++)
      s = explicitEulerStep(s, i * dt, dt, gravity);

    const double eulerPosY = posY + 0.5 * g * t * dt;

    REQUIRE_THAT(s.pos.x, WithinAbs(posX, 1e-12));
    REQUIRE_THAT(s.pos.y, WithinAbs(eulerPosY, 1e-12));
    REQUIRE_THAT(s.vel.x, WithinAbs(velX, 1e-12));
    REQUIRE_THAT(s.vel.y, WithinAbs(velY, 1e-12));
  }

  SECTION("Symplectic Euler")
  {
    State s = init;
    for (int i = 0; i < steps; i++)
      s = symplecticEulerStep(s, i * dt, dt, gravity);

    const double eulerPosY = posY - 0.5 * g * t * dt;
    REQUIRE_THAT(s.pos.x, WithinAbs(posX, 1e-12));
    REQUIRE_THAT(s.pos.y, WithinAbs(eulerPosY, 1e-12));
    REQUIRE_THAT(s.vel.x, WithinAbs(velX, 1e-12));
    REQUIRE_THAT(s.vel.y, WithinAbs(velY, 1e-12));
  }

  SECTION("Velocity Verlet")
  {
    State s = init;
    for (int i = 0; i < steps; i++)
      s = velocityVerletStep(s, i * dt, dt, gravity);

    REQUIRE_THAT(s.pos.x, WithinAbs(posX, 1e-12));
    REQUIRE_THAT(s.pos.y, WithinAbs(posY, 1e-12));
    REQUIRE_THAT(s.vel.x, WithinAbs(velX, 1e-12));
    REQUIRE_THAT(s.vel.y, WithinAbs(velY, 1e-12));
  }

  SECTION("RK4")
  {
    State s = init;
    for (int i = 0; i < steps; i++)
      s = rungeKutta4Step(s, i * dt, dt, gravity);

    REQUIRE_THAT(s.pos.x, WithinAbs(posX, 1e-12));
    REQUIRE_THAT(s.pos.y, WithinAbs(posY, 1e-12));
    REQUIRE_THAT(s.vel.x, WithinAbs(velX, 1e-12));
    REQUIRE_THAT(s.vel.y, WithinAbs(velY, 1e-12));
  }
}

TEST_CASE("Simple harmonic oscillator convergence", "[math][integrators]")
{
  const double omega = 1.0;
  const double T = 2.0;

  const State init{.pos = Vec2(1.0, 0.0), .vel = Vec2(0.0, 0.0)};

  auto oscillator = [omega](const State &s, double) -> Vec2 {
    return -omega * omega * s.pos;
  };

  const double exactPos = std::cos(omega * T);
  const double exactVel = -omega * std::sin(omega * T);

  SECTION("Explicit Euler")
  {
    for (int steps = 20; steps <= 2000; steps *= 10) {
      const double dt = T / steps;
      State s = init;
      for (int i = 0; i < steps; i++)
        s = explicitEulerStep(s, i * dt, dt, oscillator);

      // Explicit Euler's global error scales as dt.
      const double tolerance = 1.1 * dt;
      REQUIRE_THAT(s.pos.x, WithinAbs(exactPos, tolerance));
      REQUIRE_THAT(s.vel.x, WithinAbs(exactVel, tolerance));
    }
  }

  SECTION("Symplectic Euler")
  {
    for (int steps = 20; steps <= 2000; steps *= 10) {
      const double dt = T / steps;
      State s = init;
      for (int i = 0; i < steps; i++)
        s = symplecticEulerStep(s, i * dt, dt, oscillator);

      // Symplectic Euler's global error scales as dt.
      const double tolerance = 0.5 * dt;
      REQUIRE_THAT(s.pos.x, WithinAbs(exactPos, tolerance));
      REQUIRE_THAT(s.vel.x, WithinAbs(exactVel, tolerance));
    }
  }

  SECTION("Velocity Verlet")
  {
    for (int steps = 20; steps <= 2000; steps *= 10) {
      const double dt = T / steps;
      State s = init;
      for (int i = 0; i < steps; i++)
        s = velocityVerletStep(s, i * dt, dt, oscillator);

      // Velocity Verlet's global error scales as dt^2.
      const double tolerance = 0.2 * dt * dt;
      REQUIRE_THAT(s.pos.x, WithinAbs(exactPos, tolerance));
      REQUIRE_THAT(s.vel.x, WithinAbs(exactVel, tolerance));
    }
  }

  SECTION("RK4")
  {
    for (int steps = 20; steps <= 2000; steps *= 10) {
      const double dt = T / steps;
      State s = init;
      for (int i = 0; i < steps; i++)
        s = rungeKutta4Step(s, i * dt, dt, oscillator);

      // RK4's global error scales as dt^4, with a small allowance for roundoff.
      const double tolerance = 0.02 * dt * dt * dt * dt + 1e-14;
      REQUIRE_THAT(s.pos.x, WithinAbs(exactPos, tolerance));
      REQUIRE_THAT(s.vel.x, WithinAbs(exactVel, tolerance));
    }
  }
}

TEST_CASE("Time-dependent acceleration", "[math][integrators]")
{
  const double dt = 0.125;
  const int steps = 16;
  const double T = steps * dt;

  const State init{.pos = Vec2(0.0, 0.0), .vel = Vec2(0.0, 0.0)};

  auto acceleration = [](const State &, double t) -> Vec2 {
    return {t * t, 0.0};
  };

  const double exactPos = T * T * T * T / 12.0;
  const double exactVel = T * T * T / 3.0;

  SECTION("RK4")
  {
    State s = init;

    for (int i = 0; i < steps; i++)
      s = rungeKutta4Step(s, i * dt, dt, acceleration);

    REQUIRE_THAT(s.pos.x, WithinAbs(exactPos, 1e-12));
    REQUIRE_THAT(s.vel.x, WithinAbs(exactVel, 1e-12));
  }
}

TEST_CASE("Step-halving convergence", "[math][integrators]")
{
  const double T = 2.0;
  const State init{.pos = Vec2(1.0, 0.0), .vel = Vec2(0.0, 0.0)};

  auto oscillator = [](const State &s, double) -> Vec2 { return -1.0 * s.pos; };

  const double exactPos = std::cos(T);
  const double exactVel = -std::sin(T);

  auto error = [&](auto step, int steps) {
    const double dt = T / steps;
    State s = init;

    for (int i = 0; i < steps; ++i)
      s = step(s, i * dt, dt, oscillator);

    return std::hypot(s.pos.x - exactPos, s.vel.x - exactVel);
  };

  auto ratio = [&](auto step) { return error(step, 40) / error(step, 80); };

  using A = decltype(oscillator) &;

  SECTION("Explicit Euler")
  {
    REQUIRE_THAT(ratio(explicitEulerStep<A>), WithinAbs(2.0, 0.15));
  }

  SECTION("Symplectic Euler")
  {
    REQUIRE_THAT(ratio(symplecticEulerStep<A>), WithinAbs(2.0, 0.15));
  }

  SECTION("Velocity Verlet")
  {
    REQUIRE_THAT(ratio(velocityVerletStep<A>), WithinAbs(4.0, 0.15));
  }

  SECTION("RK4") { REQUIRE_THAT(ratio(rungeKutta4Step<A>), WithinAbs(16.0, 0.5)); }
}

TEST_CASE("Linear drag", "[math][integrators]")
{
  const double c = 0.5;
  const double dt = 0.01;
  const int steps = 200;
  const double T = steps * dt;

  const State init{.pos = Vec2(0.0, 0.0), .vel = Vec2(10.0, 0.0)};

  auto drag = [c](const State &s, double) -> Vec2 { return -c * s.vel; };

  const double decay = std::exp(-c * T);
  const double exactVel = init.vel.x * decay;
  const double exactPos = init.vel.x * (1.0 - decay) / c;

  SECTION("Explicit Euler")
  {
    State s = init;

    for (int i = 0; i < steps; ++i)
      s = explicitEulerStep(s, i * dt, dt, drag);

    REQUIRE_THAT(s.pos.x, WithinAbs(exactPos, 0.02));
    REQUIRE_THAT(s.vel.x, WithinAbs(exactVel, 0.01));
  }

  SECTION("Symplectic Euler")
  {
    State s = init;

    for (int i = 0; i < steps; ++i)
      s = symplecticEulerStep(s, i * dt, dt, drag);

    REQUIRE_THAT(s.pos.x, WithinAbs(exactPos, 0.05));
    REQUIRE_THAT(s.vel.x, WithinAbs(exactVel, 0.01));
  }

  SECTION("Velocity Verlet")
  {
    State s = init;

    for (int i = 0; i < steps; ++i)
      s = velocityVerletStep(s, i * dt, dt, drag);

    REQUIRE_THAT(s.pos.x, WithinAbs(exactPos, 1e-4));
    REQUIRE_THAT(s.vel.x, WithinAbs(exactVel, 1e-4));
  }

  SECTION("RK4")
  {
    State s = init;

    for (int i = 0; i < steps; ++i)
      s = rungeKutta4Step(s, i * dt, dt, drag);

    REQUIRE_THAT(s.pos.x, WithinAbs(exactPos, 1e-9));
    REQUIRE_THAT(s.vel.x, WithinAbs(exactVel, 1e-9));
  }
}

TEST_CASE("Long-term energy stability", "[math][integrators][energy]")
{
  const double dt = 0.05;
  const int steps = 30000;

  const State init{.pos = Vec2(1.0, 0.0), .vel = Vec2(0.0, 0.0)};

  auto oscillator = [](const State &s, double) -> Vec2 { return -1.0 * s.pos; };

  auto energy = [](const State &s) {
    return 0.5 * (s.vel.x * s.vel.x + s.pos.x * s.pos.x);
  };

  const double initialEnergy = energy(init);

  auto maxRelativeError = [&](auto step) {
    State s = init;
    double maxError = 0.0;

    for (int i = 0; i < steps; ++i) {
      s = step(s, i * dt, dt, oscillator);

      const double error = std::abs(energy(s) - initialEnergy) / initialEnergy;

      REQUIRE(std::isfinite(error));
      maxError = std::max(maxError, error);
    }

    return maxError;
  };

  using A = decltype(oscillator) &;

  SECTION("Symplectic Euler")
  {
    REQUIRE(maxRelativeError(symplecticEulerStep<A>) < 0.03);
  }

  SECTION("Velocity Verlet")
  {
    REQUIRE(maxRelativeError(velocityVerletStep<A>) < 0.001);
  }
}
