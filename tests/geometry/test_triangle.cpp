#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "geometry/triangle.h"
#include "material/flat_shader.h"
#include "test_helpers.h"

static const double tolerance = 1e-9;

// Every test uses the same triangle, flat in the z = 0 plane:
// A(1,1,0), B(4,1,0), C(3,4,0).
// Its normal is (B - A) x (C - A) = (3,0,0) x (2,3,0) = (0,0,9), normalised (0,0,1).

TEST_CASE("Triangle: ray through the inside hits it", "[triangle]") {
    FlatShader material(Colour(0.0, 1.0, 0.0));
    Triangle triangle(Vector(1.0, 1.0, 0.0), Vector(4.0, 1.0, 0.0), Vector(3.0, 4.0, 0.0), &material);

    // n.D = -4, n.(A - O) = -8, so t = 2 and the point is (0,-2,8) + 2*(1.5,2,-4)
    Ray ray(Vector(0.0, -2.0, 8.0), Vector(1.5, 2.0, -4.0));
    std::optional<Hit> hit = triangle.hit(ray);

    // P(3,2,0) is on the inner side of all three edges:
    // (B - A) x (P - A) = (0,0,3), (C - B) x (P - B) = (0,0,2), (A - C) x (P - C) = (0,0,4)
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, Catch::Matchers::WithinAbs(2.0, tolerance));
    requireVectorsEqual(hit->point, Vector(3.0, 2.0, 0.0));
    requireVectorsEqual(hit->normal, Vector(0.0, 0.0, 1.0));
    REQUIRE(hit->material == &material);
}

TEST_CASE("Triangle: ray that reaches the plane beside the triangle returns no hit", "[triangle]") {
    FlatShader material(Colour(0.0, 1.0, 0.0));
    Triangle triangle(Vector(1.0, 1.0, 0.0), Vector(4.0, 1.0, 0.0), Vector(3.0, 4.0, 0.0), &material);

    // Reaches the plane at P(5,2,0), on the wrong side of the edge B -> C:
    // (C - B) x (P - B) = (-1,3,0) x (1,1,0) = (0,0,-4)
    Ray ray(Vector(5.0, 2.0, 10.0), Vector(0.0, 0.0, -5.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("Triangle: triangle behind the ray returns no hit", "[triangle]") {
    FlatShader material(Colour(0.0, 1.0, 0.0));
    Triangle triangle(Vector(1.0, 1.0, 0.0), Vector(4.0, 1.0, 0.0), Vector(3.0, 4.0, 0.0), &material);

    // Same line as a ray that would hit at P(3,2,0), but going away: t would be -2
    Ray ray(Vector(3.0, 2.0, 10.0), Vector(0.0, 0.0, 5.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}
