#pragma once

#include <optional>
#include "math/vector.h"
#include "geometry/shape.h"
#include "geometry/plane.h"
#include "material/material.h"

// A flat surface bounded by three corners.
// Its normal is (b - a) x (c - a): seen from the side the normal points to,
// the corners a, b, c turn anticlockwise.
class Triangle : public Shape {
private:
    Vector _a;
    Vector _b;
    Vector _c;
    Plane _plane;  // the infinite plane the triangle lies in

    // True when `point` is on the inner side of the edge from `from` to `to`.
    bool isInsideEdge(const Vector& from, const Vector& to, const Vector& point, const Vector& normal) const;

public:
    Triangle(const Vector& a, const Vector& b, const Vector& c, Material* material);

    std::optional<Hit> hit(const Ray& ray) const override;
};
