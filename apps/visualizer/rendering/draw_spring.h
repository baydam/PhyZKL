#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>
#include <raylib.h>

namespace visualizer {

inline void drawSpring(Vector2 start, Vector2 end, Color color)
{
  constexpr int coils = 12;
  constexpr int samplesPerCoil = 24;
  constexpr int segments = coils * samplesPerCoil;

  constexpr float maxRadiusX = 8.0f;
  constexpr float radiusY = 12.0f;
  constexpr float thickness = 2.0f;

  constexpr float tau = 2.0f * std::numbers::pi_v<float>;

  const float length = end.x - start.x;

  if (length <= 0.0f) return;

  const float connector = length * 0.05f;
  const float coilLength = length - 2.0f * connector;

  const float pitch = coilLength / static_cast<float>(coils);
  const float radiusX = std::min(maxRadiusX, pitch * 0.5f);

  const Vector2 coilStart{start.x + connector, start.y};
  const Vector2 coilEnd{end.x - connector, end.y};

  DrawLineEx(start, coilStart, thickness, color);

  Vector2 previous = coilStart;

  for (int i = 1; i <= segments; ++i) {
    const float t = static_cast<float>(i) / segments;
    const float angle = tau * coils * t;

    const float taper = std::min({1.0f, t * 2.0f * coils, (1.0f - t) * 2.0f * coils});

    const Vector2 current{coilStart.x + coilLength * t +
                              radiusX * std::sin(angle) * taper,
                          coilStart.y + radiusY * std::cos(angle) * taper};

    DrawLineEx(previous, current, thickness, color);

    previous = current;
  }

  DrawLineEx(coilEnd, end, thickness, color);
}

} // namespace visualizer
