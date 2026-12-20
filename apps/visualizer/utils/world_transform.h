#pragma once

#include "core/math/vec2.h"

#include <raylib.h>

namespace visualizer {
struct WorldTransform
{
  Vector2 origin{};
  double pixelsPerMeter = 100.0;

  [[nodiscard]] Vector2 worldToScreen(const core::math::Vec2 &position) const noexcept
  {
    return {static_cast<float>(origin.x + position.x * pixelsPerMeter),
            static_cast<float>(origin.y - position.y * pixelsPerMeter)};
  }
};
} // namespace visualizer
