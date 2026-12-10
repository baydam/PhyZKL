#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <cmath>
#include <core/math/vec2.h>

TEST_CASE("Vec2", "[math][vec2]")
{
  using Catch::Matchers::WithinAbs;
  using Catch::Matchers::WithinRel;
  using core::math::Vec2;

  SECTION("Zero-vector edge case")
  {
    Vec2 zero(0.0, 0.0);
    Vec2 normCopy = zero.normalized();
    REQUIRE_FALSE(std::isnan(normCopy.x));
    REQUIRE_FALSE(std::isnan(normCopy.y));
    REQUIRE_THAT(normCopy.x, WithinAbs(0.0, 1e-6));
    REQUIRE_THAT(normCopy.y, WithinAbs(0.0, 1e-6));

    zero.normalize();
    REQUIRE_FALSE(std::isnan(zero.x));
    REQUIRE_FALSE(std::isnan(zero.y));
    REQUIRE_THAT(zero.x, WithinAbs(0.0, 1e-6));
    REQUIRE_THAT(zero.y, WithinAbs(0.0, 1e-6));
  }

  SECTION("Normalization of vector has a unit length")
  {
    Vec2 r(3.0, 4.0);
    Vec2 norm = r.normalized();
    REQUIRE_THAT(r.x, WithinAbs(3.0, 1e-6));
    REQUIRE_THAT(r.y, WithinAbs(4.0, 1e-6));
    REQUIRE_THAT(norm.length(), WithinRel(1.0, 1e-5));

    r.normalize();
    REQUIRE_THAT(r.length(), WithinRel(1.0, 1e-5));
    REQUIRE_THAT(r.x, WithinRel(0.6, 1e-5));
    REQUIRE_THAT(r.y, WithinRel(0.8, 1e-5));
  }

  SECTION("Algebra sanity checks")
  {
    Vec2 a(2.0, -4.0);
    Vec2 b(1.0, 3.0);

    Vec2 temp = a;
    temp += b;
    REQUIRE_THAT(temp.x, WithinAbs(3.0, 1e-6));
    REQUIRE_THAT(temp.y, WithinAbs(-1.0, 1e-6));

    temp -= b;
    REQUIRE_THAT(temp.x, WithinAbs(a.x, 1e-6));
    REQUIRE_THAT(temp.y, WithinAbs(a.y, 1e-6));

    temp *= 2.0;
    REQUIRE_THAT(temp.x, WithinAbs(4.0, 1e-6));
    REQUIRE_THAT(temp.y, WithinAbs(-8.0, 1e-6));

    temp /= 2.0;
    REQUIRE_THAT(temp.x, WithinRel(a.x));
    REQUIRE_THAT(temp.y, WithinRel(a.y));

    Vec2 neg = -a;
    REQUIRE_THAT(neg.x, WithinRel(-2.0));
    REQUIRE_THAT(neg.y, WithinRel(4.0));

    Vec2 lhs = a * 2.5;
    Vec2 rhs = 2.5 * a;
    REQUIRE_THAT(lhs.x, WithinRel(rhs.x));
    REQUIRE_THAT(lhs.y, WithinRel(rhs.y));
  }

  SECTION("Dot product, cross product, and perpendicular")
  {
    Vec2 v1(1.0, 2.0);
    Vec2 v2(3.0, 4.0);
    Vec2 v3(1.0, 2.0);
    REQUIRE_THAT(v1.dot(v2), WithinRel(11.0));
    REQUIRE_THAT(v1.dot(v3), WithinRel(5.0));
    REQUIRE_THAT(v2.dot(v3), WithinRel(11.0));

    // Cross product test
    Vec2 v4(1.0, 0.0);
    Vec2 v5(0.0, 1.0);
    REQUIRE_THAT(v1.cross(v4), WithinRel(-2.0));
    REQUIRE_THAT(v4.cross(v5), WithinRel(1.0));
    REQUIRE_THAT(v4.cross(v5), WithinRel(-v5.cross(v4)));

    // Perpendicular test
    Vec2 v(3.0, -4.0);
    Vec2 perp = v.perpendicular();
    REQUIRE_THAT(perp.lengthSquared(), WithinRel(v.lengthSquared()));
    REQUIRE_THAT(v.dot(perp), WithinAbs(0.0, 1e-6));
  }
}
