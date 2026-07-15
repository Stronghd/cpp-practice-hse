#pragma once

#include "triangle.h"
#include "material.h"
#include "sphere.h"
#include "vector.h"

struct Object {
    const Material* material = nullptr;
    Triangle polygon;

    Vector vertex_normals[3];
    bool normals_t = false;

    const Vector* GetNormal(size_t index) const {
        if (normals_t) {
            return &vertex_normals[index];
        }
        return nullptr;
    }
};

struct SphereObject {
    const Material* material = nullptr;
    Sphere sphere;
};
