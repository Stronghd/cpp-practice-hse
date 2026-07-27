#pragma once

#include "options/camera_options.h"
#include "options/render_options.h"
#include "scene.h"

#include "geometry.h"
#include "ray.h"
#include "intersection.h"
#include "image.h"

#include <cmath>
#include <filesystem>
#include <limits>
#include <vector>
#include <algorithm>
#include <optional>

namespace {

inline Vector Mul(const Vector& a, const Vector& b) {
    return Vector(a[0] * b[0], a[1] * b[1], a[2] * b[2]);
}

inline Vector Scale(const Vector& a, double s) {
    return Vector(a[0] * s, a[1] * s, a[2] * s);
}

inline Vector Negate(const Vector& a) {
    return Vector(-a[0], -a[1], -a[2]);
}

}  // namespace

struct HitInfo {
    Intersection intersection;
    const Material* material;
};

inline std::optional<HitInfo> FindClosestHit(const Scene& scene, const Ray& ray) {
    std::optional<Intersection> closest_hit = std::nullopt;
    const Material* material = nullptr;
    double mn_dst = std::numeric_limits<double>::infinity();

    for (const Object& obj : scene.GetObjects()) {
        std::optional<Intersection> hit = GetIntersection(ray, obj.polygon);
        if (hit && hit->GetDistance() < mn_dst) {
            mn_dst = hit->GetDistance();

            Vector normal = hit->GetNormal();

            if (obj.normals_t) {
                Vector bary = GetBarycentricCoords(obj.polygon, hit->GetPosition());
                const Vector& n0 = obj.vertex_normals[0];
                const Vector& n1 = obj.vertex_normals[1];
                const Vector& n2 = obj.vertex_normals[2];

                normal = Vector(n0[0] * bary[0] + n1[0] * bary[1] + n2[0] * bary[2],
                                n0[1] * bary[0] + n1[1] * bary[1] + n2[1] * bary[2],
                                n0[2] * bary[0] + n1[2] * bary[1] + n2[2] * bary[2]);
                normal.Normalize();
            }

            if (DotProduct(ray.GetDirection(), normal) > 0.0) {
                normal = Negate(normal);
            }

            closest_hit = Intersection(hit->GetPosition(), normal, hit->GetDistance());
            material = obj.material;
        }
    }

    for (const SphereObject& sphere_obj : scene.GetSphereObjects()) {
        std::optional<Intersection> hit = GetIntersection(ray, sphere_obj.sphere);
        if (hit && hit->GetDistance() < mn_dst) {
            mn_dst = hit->GetDistance();
            closest_hit = hit;
            material = sphere_obj.material;
        }
    }

    if (!closest_hit) {
        return std::nullopt;
    }
    return HitInfo{*closest_hit, material};
}

inline std::optional<Intersection> FindClosestIntersection(const Scene& scene, const Ray& ray) {
    auto hit = FindClosestHit(scene, ray);
    if (!hit) {
        return std::nullopt;
    }
    return hit->intersection;
}

inline Vector TraceRay(const Scene& scene, const Ray& ray, int depth, bool inside) {
    auto hit = FindClosestHit(scene, ray);
    if (!hit || hit->material == nullptr) {
        return Vector(0.0, 0.0, 0.0);
    }

    const Material& mat = *hit->material;
    const Vector& normal = hit->intersection.GetNormal();
    const Vector& position = hit->intersection.GetPosition();
    const Vector& ray_dir = ray.GetDirection();

    double al0 = mat.albedo[0];
    double al1 = mat.albedo[1];
    double al2 = mat.albedo[2];

    Vector color = mat.ambient_color + mat.intensity;

    Vector diffuse_sum(0.0, 0.0, 0.0);
    Vector specular_sum(0.0, 0.0, 0.0);

    for (const Light& light : scene.GetLights()) {
        Vector to_light = light.position - position;
        double light_dist = Length(to_light);
        Vector light_dir = to_light;
        light_dir.Normalize();

        Ray shadow_ray(position + Scale(normal, kEpsilon), light_dir);
        auto shadow_hit = FindClosestHit(scene, shadow_ray);
        if (shadow_hit && shadow_hit->intersection.GetDistance() < light_dist) {
            continue;
        }

        double diff = std::max(0.0, DotProduct(light_dir, normal));
        diffuse_sum = diffuse_sum + Scale(light.intensity, diff);

        Vector reflected_light = Reflect(Negate(light_dir), normal);
        double spec_angle = std::max(0.0, DotProduct(reflected_light, Negate(ray_dir)));
        double spec = std::pow(spec_angle, mat.specular_exponent);
        specular_sum = specular_sum + Scale(light.intensity, spec);
    }

    Vector diffuse_term = Mul(mat.diffuse_color, diffuse_sum);
    Vector specular_term = Mul(mat.specular_color, specular_sum);

    color = color + Scale(diffuse_term + specular_term, al0);

    if (depth > 0) {
        if (al1 != 0.0 && !inside) {
            Vector reflect_dir = Reflect(ray_dir, normal);
            Ray reflect_ray(position + Scale(normal, kEpsilon), reflect_dir);
            Vector reflect_color = TraceRay(scene, reflect_ray, depth - 1, false);
            color = color + Scale(reflect_color, al1);
        }

        if (al2 != 0.0) {
            double eta = inside ? mat.refraction_index : 1.0 / mat.refraction_index;
            auto refracted = Refract(ray_dir, normal, eta);
            if (refracted) {
                Ray refract_ray(position - Scale(normal, kEpsilon), *refracted);
                Vector refract_color = TraceRay(scene, refract_ray, depth - 1, !inside);
                double al2_effective = inside ? 1.0 : al2;
                color = color + Scale(refract_color, al2_effective);
            }
        }
    }

    return color;
}

Image Render(const std::filesystem::path& path, const CameraOptions& camera_opts,
             const RenderOptions& render_opts) {
    Scene scene = ReadScene(path.string());
    Image result(camera_opts.screen_width, camera_opts.screen_height);

    Vector forward = camera_opts.look_to - camera_opts.look_from;
    forward.Normalize();

    Vector up(0.0, 1.0, 0.0);
    if (std::abs(forward[0]) < 1e-6 && std::abs(forward[2]) < 1e-6) {
        up = Vector(0.0, 0.0, (forward[1] > 0.0) ? 1.0 : -1.0);
    }

    Vector right = CrossProduct(forward, up);
    right.Normalize();
    Vector true_up = CrossProduct(right, forward);

    double fov_radians = camera_opts.fov;
    double aspect_ratio = static_cast<double>(camera_opts.screen_width) / camera_opts.screen_height;
    double viewport_height = 2.0 * std::tan(fov_radians / 2.0);
    double viewport_width = aspect_ratio * viewport_height;

    if (render_opts.mode == RenderMode::kFull) {
        std::vector<Vector> hdr_buffer(camera_opts.screen_width * camera_opts.screen_height,
                                       Vector(0.0, 0.0, 0.0));

        for (int y = 0; y < camera_opts.screen_height; ++y) {
            for (int x = 0; x < camera_opts.screen_width; ++x) {
                double ndc_x =
                    (2.0 * (x + 0.5) / camera_opts.screen_width - 1.0) * viewport_width / 2.0;
                double ndc_y =
                    (1.0 - 2.0 * (y + 0.5) / camera_opts.screen_height) * viewport_height / 2.0;

                Vector dir_x = Scale(right, ndc_x);
                Vector dir_y = Scale(true_up, ndc_y);

                Vector ray_dir = forward + dir_x + dir_y;
                ray_dir.Normalize();

                Ray ray(camera_opts.look_from, ray_dir);
                Vector color = TraceRay(scene, ray, render_opts.depth, false);

                hdr_buffer[y * camera_opts.screen_width + x] = color;
            }
        }

        double max_c = 0.0;
        for (const Vector& v : hdr_buffer) {
            max_c = std::max({max_c, v[0], v[1], v[2]});
        }
        if (max_c <= 0.0) {
            max_c = 1.0;
        }
        double c_sq = max_c * max_c;

        for (int y = 0; y < camera_opts.screen_height; ++y) {
            for (int x = 0; x < camera_opts.screen_width; ++x) {
                const Vector& v_in = hdr_buffer[y * camera_opts.screen_width + x];

                double out_r = (v_in[0] * (1.0 + v_in[0] / c_sq)) / (1.0 + v_in[0]);
                double out_g = (v_in[1] * (1.0 + v_in[1] / c_sq)) / (1.0 + v_in[1]);
                double out_b = (v_in[2] * (1.0 + v_in[2] / c_sq)) / (1.0 + v_in[2]);

                double gamma_r = std::pow(out_r, 1.0 / 2.2);
                double gamma_g = std::pow(out_g, 1.0 / 2.2);
                double gamma_b = std::pow(out_b, 1.0 / 2.2);

                int r = std::clamp(static_cast<int>(gamma_r * 255.0), 0, 255);
                int g = std::clamp(static_cast<int>(gamma_g * 255.0), 0, 255);
                int b = std::clamp(static_cast<int>(gamma_b * 255.0), 0, 255);

                result.SetPixel(RGB{r, g, b}, y, x);
            }
        }

        return result;
    }

    std::vector<double> depth_buffer;
    if (render_opts.mode == RenderMode::kDepth) {
        depth_buffer.resize(camera_opts.screen_width * camera_opts.screen_height, -1.0);
    }

    for (int y = 0; y < camera_opts.screen_height; ++y) {
        for (int x = 0; x < camera_opts.screen_width; ++x) {
            double ndc_x =
                (2.0 * (x + 0.5) / camera_opts.screen_width - 1.0) * viewport_width / 2.0;
            double ndc_y =
                (1.0 - 2.0 * (y + 0.5) / camera_opts.screen_height) * viewport_height / 2.0;

            Vector dir_x = Scale(right, ndc_x);
            Vector dir_y = Scale(true_up, ndc_y);

            Vector ray_dir = forward + dir_x + dir_y;
            ray_dir.Normalize();

            Ray ray(camera_opts.look_from, ray_dir);
            auto hit = FindClosestIntersection(scene, ray);

            if (render_opts.mode == RenderMode::kNormal) {
                if (hit) {
                    Vector normal = hit->GetNormal();

                    int r = static_cast<int>((normal[0] * 0.5 + 0.5) * 255.0);
                    int g = static_cast<int>((normal[1] * 0.5 + 0.5) * 255.0);
                    int b = static_cast<int>((normal[2] * 0.5 + 0.5) * 255.0);

                    r = std::clamp(r, 0, 255);
                    g = std::clamp(g, 0, 255);
                    b = std::clamp(b, 0, 255);

                    result.SetPixel(RGB{r, g, b}, y, x);
                } else {
                    result.SetPixel(RGB{0, 0, 0}, y, x);
                }
            } else if (render_opts.mode == RenderMode::kDepth) {
                if (hit) {
                    depth_buffer[y * camera_opts.screen_width + x] = hit->GetDistance();
                }
            }
        }
    }

    if (render_opts.mode == RenderMode::kDepth) {
        double max_d = 0.0;
        for (double d : depth_buffer) {
            if (d > max_d) {
                max_d = d;
            }
        }

        for (int y = 0; y < camera_opts.screen_height; ++y) {
            for (int x = 0; x < camera_opts.screen_width; ++x) {
                double d = depth_buffer[y * camera_opts.screen_width + x];
                if (d < 0.0) {
                    result.SetPixel(RGB{255, 255, 255}, y, x);
                } else {
                    int c = static_cast<int>((d / max_d) * 255.0);
                    c = std::clamp(c, 0, 255);
                    result.SetPixel(RGB{c, c, c}, y, x);
                }
            }
        }
    }

    return result;
}
