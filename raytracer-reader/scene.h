#pragma once

#include "material.h"
#include "vector.h"
#include "object.h"
#include "light.h"

#include <vector>
#include <unordered_map>
#include <string>
#include <filesystem>
#include <fstream>

class Scene {
public:
    const std::vector<Object>& GetObjects() const {
        return objects_;
    }
    const std::vector<SphereObject>& GetSphereObjects() const {
        return sphere_objects_;
    }
    const std::vector<Light>& GetLights() const {
        return lights_;
    }
    const std::unordered_map<std::string, Material>& GetMaterials() const {
        return materials_;
    }

    friend Scene ReadScene(const std::filesystem::path& path);

private:
    std::vector<Object> objects_;
    std::vector<SphereObject> sphere_objects_;
    std::vector<Light> lights_;
    std::unordered_map<std::string, Material> materials_;
};

inline std::pair<int, int> ParserV(const std::string& t, int v_size, int vn_size) {
    int v_idx = -1;
    int vn_idx = -1;

    std::istringstream ss(t);
    std::string v_str, vt_str, vn_str;
    std::getline(ss, v_str, '/');
    std::getline(ss, vt_str, '/');
    std::getline(ss, vn_str, '/');
    if (!v_str.empty()) {
        int tmp = std::stoi(v_str);
        if (tmp > 0) {
            v_idx = tmp - 1;
        } else if (tmp < 0) {
            v_idx = v_size + tmp;
        }
    }
    if (!vn_str.empty()) {
        int tmp = std::stoi(vn_str);
        if (tmp > 0) {
            vn_idx = tmp - 1;
        } else if (tmp < 0) {
            vn_idx = vn_size + tmp;
        }
    }

    return {v_idx, vn_idx};
}

inline std::unordered_map<std::string, Material> ReadMaterials(const std::filesystem::path& path) {
    std::unordered_map<std::string, Material> materials;

    std::ifstream file(path);
    std::string line;
    Material* current = nullptr;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string type;

        if (!(ss >> type)) {
            continue;
        }
        if (type == "newmtl") {
            std::string name;
            ss >> name;
            current = &materials[name];
            current->name = name;
            current->albedo = Vector(1.0, 0.0, 0.0);
            current->specular_exponent = 1.0;
            current->refraction_index = 1.0;
        } else if (current != nullptr) {
            if (type == "Ka") {
                double r, g, b;
                ss >> r >> g >> b;
                current->ambient_color = Vector(r, g, b);
            } else if (type == "Kd") {
                double r, g, b;
                ss >> r >> g >> b;
                current->diffuse_color = Vector(r, g, b);
            } else if (type == "Ks") {
                double r, g, b;
                ss >> r >> g >> b;
                current->specular_color = Vector(r, g, b);
            } else if (type == "Ke") {
                double r, g, b;
                ss >> r >> g >> b;
                current->intensity = Vector(r, g, b);
            } else if (type == "al") {
                double r, g, b;
                ss >> r >> g >> b;
                current->albedo = Vector(r, g, b);
            } else if (type == "Ns") {
                ss >> current->specular_exponent;
            } else if (type == "Ni") {
                ss >> current->refraction_index;
            }
        }
    }
    return materials;
}

inline Scene ReadScene(const std::filesystem::path& path) {
    Scene result;
    std::vector<Vector> space;
    std::vector<Vector> normals;
    const Material* curr = nullptr;

    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string type;
        if (!(ss >> type)) {
            continue;
        }
        if (type == "v") {
            double x, y, z;
            ss >> x >> y >> z;
            space.push_back(Vector(x, y, z));
        } else if (type == "vn") {
            double x, y, z;
            ss >> x >> y >> z;
            normals.push_back(Vector(x, y, z));
        } else if (type == "S") {
            double x, y, z, r;
            ss >> x >> y >> z >> r;
            SphereObject obj{curr, Sphere(Vector(x, y, z), r)};
            result.sphere_objects_.push_back(obj);
        } else if (type == "P") {
            double x, y, z, r, g, b;
            ss >> x >> y >> z >> r >> g >> b;
            Light light;
            light.position = Vector(x, y, z);
            light.intensity = Vector(r, g, b);
            result.lights_.push_back(light);
        } else if (type == "mtllib") {
            std::string filename;
            ss >> filename;
            auto mtl_path = path.parent_path() / filename;
            auto loaded_mats = ReadMaterials(mtl_path);
            for (const auto& [name, mat] : loaded_mats) {
                result.materials_[name] = mat;
            }
        } else if (type == "usemtl") {
            std::string name;
            ss >> name;
            curr = &result.materials_[name];
        } else if (type == "f") {
            std::vector<std::pair<int, int>> idxs;
            std::string token;

            while (ss >> token) {
                idxs.push_back(ParserV(token, space.size(), normals.size()));
            }
            for (size_t i = 1; i + 1 < idxs.size(); ++i) {
                Object obj{
                    curr,
                    Triangle{space[idxs[0].first], space[idxs[i].first], space[idxs[i + 1].first]},
                    {},
                    false};
                if (idxs[0].second != -1) {
                    obj.normals_t = true;
                    obj.vertex_normals[0] = normals[idxs[0].second];
                    obj.vertex_normals[1] = normals[idxs[i].second];
                    obj.vertex_normals[2] = normals[idxs[i + 1].second];
                }
                result.objects_.push_back(obj);
            }
        }
    }
    return result;
}
