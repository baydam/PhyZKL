#include "oscillator_scene.h"

#include "../rendering/draw_spring.h"

#include <algorithm>

namespace visualizer {

OscillatorScene::OscillatorScene()
{
  for (std::size_t i = 0; i < IntegratorCount; ++i) {
    _oscillators[i].integrator = ComparedIntegrators[i];
  }

  reset();
}

void OscillatorScene::reset()
{
  _time = 0.0;

  for (std::size_t i = 0; i < IntegratorCount; ++i) {
    auto &particle = _oscillators[i].particle;

    particle.mass = _mass;
    particle.state.pos = {_initialDisplacement, 0.0};
    particle.state.vel = {0.0, 0.0};

    _histories[i].clear();
  }

  _initialEnergy = _oscillators[0].energy(_stiffness);

  _recordSamples();
}

void OscillatorScene::step(double dt)
{
  for (auto &oscillator : _oscillators) {
    oscillator.step(_time, dt, _stiffness);
  }

  _time += dt;

  _recordSamples();
}

void OscillatorScene::drawWorld(const WorldTransform &transform) const
{
  constexpr std::array<Color, IntegratorCount> colors{RED, ORANGE, GREEN, SKYBLUE};

  constexpr std::array<const char *, IntegratorCount> labels{
      "Explicit Euler", "Symplectic Euler", "Velocity Verlet", "Runge-Kutta 4"};

  constexpr float laneSpacing = 135.0f;
  constexpr float radius = 16.0f;
  constexpr float restLength = 250.0f;
  constexpr float center = (static_cast<float>(IntegratorCount) - 1.0f) * 0.5f;

  for (std::size_t i = 0; i < IntegratorCount; ++i) {
    const auto &oscillator = _oscillators[i];

    if (!oscillator.visible) continue;

    const Color color = colors[i];

    const float yOffset = (static_cast<float>(i) - center) * laneSpacing;

    Vector2 position = transform.worldToScreen(oscillator.particle.state.pos);

    position.y += yOffset;

    const float equilibriumX = transform.origin.x;
    const float laneY = transform.origin.y + yOffset;

    const Vector2 anchor{equilibriumX - restLength, laneY};

    // Integrator label
    DrawText(labels[i], static_cast<int>(anchor.x), static_cast<int>(laneY - 48.0f), 20,
             color);

    /// Equilibrium marker
    constexpr float markerHeight = 30.0f;
    constexpr float dashLength = 5.0f;
    constexpr float gapLength = 4.0f;

    for (float y = laneY - markerHeight; y < laneY + markerHeight;
         y += dashLength + gapLength) {
      DrawLineEx({equilibriumX, y},
                 {equilibriumX, std::min(y + dashLength, laneY + markerHeight)}, 1.5f,
                 GRAY);
    }

    // Fixed wall
    DrawRectangleV({anchor.x - 8.0f, laneY - 25.0f}, {8.0f, 50.0f}, LIGHTGRAY);

    // Spring
    drawSpring(anchor, position, color);

    // Mass
    DrawCircleV(position, radius, color);
  }
}

void OscillatorScene::drawUI() {}

void OscillatorScene::_recordSamples()
{
  for (std::size_t i = 0; i < IntegratorCount; ++i) {
    const auto &oscillator = _oscillators[i];
    const auto &state = oscillator.particle.state;

    const double energy = oscillator.energy(_stiffness);

    const double relativeError =
        _initialEnergy > 0.0 ? (energy - _initialEnergy) / _initialEnergy : 0.0;

    _histories[i].push({.time = _time,
                        .displacement = state.pos.x,
                        .velocity = state.vel.x,
                        .relativeEnergyError = relativeError});
  }
}

} // namespace visualizer
