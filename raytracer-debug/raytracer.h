#pragma once

#include "options/camera_options.h"
#include "options/render_options.h"
#include "scene.h"
#include <string>

#include "raytracer.h"
#include "geometry.h"
#include "ray.h"
#include "intersection.h"
#include "image.h"
#include <cmath>
#include <filesystem>
#include <limits>
#include <vector>
#include <algorithm>

std::optional<Intersection> FindClosestIntersection(const Scene& scene, const Ray& ray) {
    std::optional<Intersection> closest_hit = std::nullopt;
    double mn_dst = std::numeric_limits<double>::infinity();

    for (const Object& obj : scene.GetObjects()) {
        std::optional<Intersection> hit = GetIntersection(ray, obj.polygon);
        if (hit && hit->GetDistance() < mn_dst) {
            mn_dst = hit->GetDistance();

            Vector normal = hit->GetNormal();

            if (obj.normals_t) {
                Vector bary = GetBarycentricCoords(obj.polygon, hit->GetPosition());
                Vector n0 = obj.vertex_normals[0];
                Vector n1 = obj.vertex_normals[1];
                Vector n2 = obj.vertex_normals[2];

                normal = Vector(n0[0] * bary[0] + n1[0] * bary[1] + n2[0] * bary[2],
                                n0[1] * bary[0] + n1[1] * bary[1] + n2[1] * bary[2],
                                n0[2] * bary[0] + n1[2] * bary[1] + n2[2] * bary[2]);
                normal.Normalize();

                if (DotProduct(ray.GetDirection(), normal) > 0.0) {
                    normal = Vector(-normal[0], -normal[1], -normal[2]);
                }
            }

            closest_hit = Intersection(hit->GetPosition(), normal, hit->GetDistance());
        }
    }

    for (const SphereObject& sphere_obj : scene.GetSphereObjects()) {
        std::optional<Intersection> hit = GetIntersection(ray, sphere_obj.sphere);
        if (hit && hit->GetDistance() < mn_dst) {
            mn_dst = hit->GetDistance();
            closest_hit = hit;
        }
    }

    return closest_hit;
}

Image Render(const std::filesystem::path& path, const CameraOptions& camera_opts,
             const RenderOptions& render_opts) {

    Scene scene = ReadScene(path);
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

            Vector dir_x(right[0] * ndc_x, right[1] * ndc_x, right[2] * ndc_x);
            Vector dir_y(true_up[0] * ndc_y, true_up[1] * ndc_y, true_up[2] * ndc_y);

            Vector ray_dir = forward + dir_x + dir_y;
            ray_dir.Normalize();

            Ray ray(camera_opts.look_from, ray_dir);
            auto tmp = FindClosestIntersection(scene, ray);

            if (render_opts.mode == RenderMode::kNormal) {
                if (tmp) {
                    Vector normal = tmp->GetNormal();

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
                if (tmp) {
                    depth_buffer[y * camera_opts.screen_width + x] = tmp->GetDistance();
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
