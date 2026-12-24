#pragma once

#include "core/math/integrator.h"
#include "core/physics/forces.h"

namespace visualizer {

struct Oscillator
{
  core::physics::Particle particle{};
  core::math::Integrator integrator = core::math::Integrator::RungeKutta4;
  bool visible = true;

  [[nodiscard]] double energy(double stiffness) const
  {
    return particle.kineticEnergy() +
           core::physics::springPotential(particle, {}, stiffness);
  }

  void step(double time, double dt, double stiffness)
  {
    using namespace core::math;

    const auto acceleration = [&](const State &state, double) {
      const core::physics::Particle sample{.state = state, .mass = particle.mass};

      return core::physics::springForce(sample, {}, stiffness) * sample.invMass();
    };

    particle.state = integrate(integrator, particle.state, time, dt, acceleration);
  }
};

} // namespace visualizer
