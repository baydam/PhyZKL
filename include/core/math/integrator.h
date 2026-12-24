#pragma once

#include "core/math/integrators.h"

#include <stdexcept>

namespace core::math {

enum class Integrator
{
  ExplicitEuler,
  SymplecticEuler,
  VelocityVerlet,
  RungeKutta4
};

template <Acceleration A>
[[nodiscard]] constexpr State integrate(Integrator method, const State &state,
                                        double time, double dt, A &&acceleration)
{
  switch (method) {
    case Integrator::ExplicitEuler:
      return explicitEulerStep(state, time, dt, acceleration);

    case Integrator::SymplecticEuler:
      return symplecticEulerStep(state, time, dt, acceleration);

    case Integrator::VelocityVerlet:
      return velocityVerletStep(state, time, dt, acceleration);

    case Integrator::RungeKutta4:
      return rungeKutta4Step(state, time, dt, acceleration);
  }

  throw std::invalid_argument("Unknown integration method");
}

} // namespace core::math
