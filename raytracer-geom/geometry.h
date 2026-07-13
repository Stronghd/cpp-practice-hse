#pragma once

#include "vector.h"
#include "sphere.h"
#include "intersection.h"
#include "triangle.h"
#include "ray.h"

#include <optional>
#include <cmath>
const double kEpsilon = std::numeric_limits<float>::epsilon();

std::optional<Intersection> GetIntersection(const Ray& ray, const Sphere& sphere) {
    Vector l = ray.GetOrigin() - sphere.GetCenter();
    Vector ray_dir = ray.GetDirection();

    double a = 1.0;
    double b = 2.0 * DotProduct(ray_dir, l);
    double c = DotProduct(l, l) - sphere.GetRadius() * sphere.GetRadius();

    double d = b * b - 4.0 * a * c;

    if (d < 0.0) {
        return std::nullopt;
    }

    double x1 = (-b - std::sqrt(d)) / (2.0 * a);
    double x2 = (-b + std::sqrt(d)) / (2.0 * a);

    double x = -1.0;

    if (x1 > kEpsilon) {
        x = x1;
    } else if (x2 > kEpsilon) {
        x = x2;
    } else {
        return std::nullopt;
    }

    Vector origin = ray.GetOrigin();
    Vector position(origin[0] + ray_dir[0] * x, origin[1] + ray_dir[1] * x,
                    origin[2] + ray_dir[2] * x);

    Vector normal = position - sphere.GetCenter();
    normal.Normalize();

    if (DotProduct(ray_dir, normal) > 0.0) {
        normal = Vector(-normal[0], -normal[1], -normal[2]);
    }
    return Intersection(position, normal, x);
}
std::optional<Intersection> GetIntersection(const Ray& ray, const Triangle& triangle) {

    Vector edge1 = triangle[1] - triangle[0];
    Vector edge2 = triangle[2] - triangle[0];

    Vector ray_dir = ray.GetDirection();
    Vector ray_cross_e2 = CrossProduct(ray_dir, edge2);

    double det = DotProduct(edge1, ray_cross_e2);

    if (std::fabs(det) < kEpsilon) {
        return std::nullopt;
    }

    double inv_det = 1.0 / det;
    Vector s = ray.GetOrigin() - triangle[0];

    double u = inv_det * DotProduct(s, ray_cross_e2);
    if (u < -kEpsilon || u - 1.0 > kEpsilon) {
        return std::nullopt;
    }

    Vector s_cross_e1 = CrossProduct(s, edge1);
    double v = inv_det * DotProduct(ray_dir, s_cross_e1);
    if (v < -kEpsilon || u + v - 1.0 > kEpsilon) {
        return std::nullopt;
    }

    double t = inv_det * DotProduct(edge2, s_cross_e1);

    if (t > kEpsilon) {
        Vector origin = ray.GetOrigin();
        Vector position(origin[0] + ray_dir[0] * t, origin[1] + ray_dir[1] * t,
                        origin[2] + ray_dir[2] * t);

        Vector normal = CrossProduct(edge1, edge2);
        normal.Normalize();

        if (DotProduct(ray_dir, normal) > 0.0) {
            normal = Vector(-normal[0], -normal[1], -normal[2]);
        }

        return Intersection(position, normal, t);
    }

    return std::nullopt;
}

Vector Reflect(const Vector& ray, const Vector& normal) {
    double dot_ni = DotProduct(ray, normal);
    return Vector(ray[0] - 2.0 * dot_ni * normal[0], ray[1] - 2.0 * dot_ni * normal[1],
                  ray[2] - 2.0 * dot_ni * normal[2]);
}
std::optional<Vector> Refract(const Vector& ray, const Vector& normal, double eta) {
    double dot_ni = DotProduct(normal, ray);

    double k = 1.0 - eta * eta * (1.0 - dot_ni * dot_ni);
    if (k < 0.0) {
        return std::nullopt;
    }
    double factor = eta * dot_ni + std::sqrt(k);
    return Vector(eta * ray[0] - factor * normal[0], eta * ray[1] - factor * normal[1],
                  eta * ray[2] - factor * normal[2]);
}
Vector GetBarycentricCoords(const Triangle& triangle, const Vector& point) {
    Vector a = triangle[0];
    Vector b = triangle[1];
    Vector c = triangle[2];

    Vector n = CrossProduct(b - a, c - a);
    double n_sq = DotProduct(n, n);

    Vector n_a = CrossProduct(b - point, c - point);
    Vector n_b = CrossProduct(c - point, a - point);
    Vector n_c = CrossProduct(a - point, b - point);

    double u = DotProduct(n, n_a) / n_sq;
    double v = DotProduct(n, n_b) / n_sq;
    double w = DotProduct(n, n_c) / n_sq;

    return Vector(u, v, w);
}
