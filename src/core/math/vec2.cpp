#include "core/math/vec2.h"

#include <cmath>

using namespace core::math;

double Vec2::length() const { return std::sqrt(lengthSquared()); }

Vec2 Vec2::normalized() const
{
  // Check for zero length to avoid division by zero
  double len = length();
  if (len == 0.0) {
    return Vec2(0.0, 0.0);
  }
  return Vec2(x / len, y / len);
}

void Vec2::normalize() { *this = normalized(); }
