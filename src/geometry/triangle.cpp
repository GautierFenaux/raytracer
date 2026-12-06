#include "triangle.h"

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, Material* material)
    : _a(a), _b(b), _c(c), _plane(a, (b - a).cross(c - a), material) {}

bool Triangle::isInsideEdge(const Vector& from, const Vector& to, const Vector& point, const Vector& normal) const {
    // The cross product of the edge with the vector to the point is
    // perpendicular to the triangle. It points the same way as the normal
    // when the point is on the inner side of the edge.
    Vector edge = to - from;
    Vector toPoint = point - from;
    return edge.cross(toPoint).dot(normal) >= 0.0;
}

std::optional<Hit> Triangle::hit(const Ray& ray) const {
    // Half of the work is the plane's: where does the ray reach it, if at all?
    std::optional<Hit> hit = _plane.hit(ray);
    if (!hit.has_value()) {
        return std::nullopt;
    }

    // The plane is infinite: the point only counts if it is
    // on the inner side of all three edges.
    bool inside = isInsideEdge(_a, _b, hit->point, hit->normal)
               && isInsideEdge(_b, _c, hit->point, hit->normal)
               && isInsideEdge(_c, _a, hit->point, hit->normal);
    if (!inside) {
        return std::nullopt;
    }

    return hit;
}
