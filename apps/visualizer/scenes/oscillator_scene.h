#pragma once

#include "../utils/cyclic_buffer.h"
#include "core/math/integrator.h"
#include "oscillator.h"
#include "scene.h"

#include <array>
#include <cstddef>

namespace visualizer {

struct Sample
{
  double time{};
  double displacement{};
  double velocity{};
  double relativeEnergyError{};
};

class OscillatorScene : public Scene
{
public:
  OscillatorScene();

  void reset() override;
  void step(double dt) override;
  void drawWorld(const WorldTransform &transform) const override;
  void drawUI() override;

private:
  using Integrator = core::math::Integrator;

  void _recordSamples();

  static constexpr std::array ComparedIntegrators{
      Integrator::ExplicitEuler, Integrator::SymplecticEuler,
      Integrator::VelocityVerlet, Integrator::RungeKutta4};

  static constexpr std::size_t IntegratorCount = ComparedIntegrators.size();
  static constexpr std::size_t HistoryCapacity = 2048;

  std::array<Oscillator, IntegratorCount> _oscillators{};

  std::array<CyclicBuffer<Sample, HistoryCapacity>, IntegratorCount> _histories{};

  double _mass = 1.0;
  double _stiffness = 10.0;
  double _initialDisplacement = 1.0;

  double _time = 0.0;
  double _initialEnergy = 0.0;
};

} // namespace visualizer
