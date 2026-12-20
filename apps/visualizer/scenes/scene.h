#pragma once

#include "../utils/world_transform.h"

namespace visualizer {
class Scene
{
public:
  virtual ~Scene() = default;

  virtual void reset() = 0;

  virtual void step(double dt) = 0;

  virtual void drawWorld(const WorldTransform &transform) const = 0;

  virtual void drawUI() = 0;
};
} // namespace visualizer
