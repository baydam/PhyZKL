#pragma once

#include <cassert>

namespace core::math {
struct Vec2
{
  // Vec2 represents a 2-dimensional vector.
  // x, y: x, y coordinates of vector
  double x = 0.0;
  double y = 0.0;

  [[nodiscard]] constexpr double lengthSquared() const { return x * x + y * y; }
  // Return the length (magnitude) of this vector
  [[nodiscard]] double length() const;
  [[nodiscard]] Vec2 normalized() const;
  void normalize();

  [[nodiscard]] constexpr double dot(const Vec2 &rhs) const
  {
    return x * rhs.x + y * rhs.y;
  }

  // Cross product of two vectors
  // Returns the magnitude of the vector perpendicular to both vectors
  [[nodiscard]] constexpr double cross(const Vec2 &rhs) const
  {
    return x * rhs.y - y * rhs.x;
  }
  [[nodiscard]] constexpr Vec2 perpendicular() const { return Vec2(-y, x); }

  constexpr Vec2 &operator+=(const Vec2 &rhs)
  {
    x += rhs.x;
    y += rhs.y;
    return *this;
  }

  constexpr Vec2 &operator-=(const Vec2 &rhs)
  {
    x -= rhs.x;
    y -= rhs.y;
    return *this;
  }

  constexpr Vec2 &operator*=(double s)
  {
    x *= s;
    y *= s;
    return *this;
  }

  constexpr Vec2 &operator/=(double s)
  {
    assert(s != 0.0 && "Dividing a Vec2 by 0");
    x /= s;
    y /= s;
    return *this;
  }

  [[nodiscard]] constexpr Vec2 operator-() const { return {-x, -y}; }
  [[nodiscard]] bool operator==(const Vec2 &) const = default;

  friend constexpr Vec2 operator+(Vec2 lhs, const Vec2 &rhs)
  {
    lhs += rhs;
    return lhs;
  }

  friend constexpr Vec2 operator-(Vec2 lhs, const Vec2 &rhs)
  {
    lhs -= rhs;
    return lhs;
  }

  friend constexpr Vec2 operator*(Vec2 lhs, double s)
  {
    lhs *= s;
    return lhs;
  }

  friend constexpr Vec2 operator*(double s, Vec2 rhs)
  {
    rhs *= s;
    return rhs;
  }

  friend constexpr Vec2 operator/(Vec2 lhs, double s)
  {
    lhs /= s;
    return lhs;
  }

  friend constexpr Vec2 operator/(double s, Vec2 lhs)
  {
    lhs /= s;
    return lhs;
  }

  // TODO
  // - angle()
  // - distance()
  // - distanceSquared()
};
} // namespace core::math
