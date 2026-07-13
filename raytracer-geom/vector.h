#pragma once

#include <array>
#include <cstddef>
#include <cmath>

class Vector {
public:
    Vector() {
        data_[0] = 0;
        data_[1] = 0;
        data_[2] = 0;
    }
    Vector(double x, double y, double z) {
        data_[0] = x;
        data_[1] = y;
        data_[2] = z;
    }

    double& operator[](size_t ind) {
        return data_[ind];
    }
    double operator[](size_t ind) const {
        return data_[ind];
    }

    Vector operator+(const Vector& other) const {
        return Vector(data_[0] + other.data_[0], data_[1] + other.data_[1],
                      data_[2] + other.data_[2]);
    }

    Vector operator-(const Vector& other) const {
        return Vector(data_[0] - other.data_[0], data_[1] - other.data_[1],
                      data_[2] - other.data_[2]);
    }
    void Normalize() {
        double len = std::sqrt(data_[0] * data_[0] + data_[1] * data_[1] + data_[2] * data_[2]);
        data_[0] /= len;
        data_[1] /= len;
        data_[2] /= len;
    }

private:
    std::array<double, 3> data_;
};

inline double DotProduct(const Vector& a, const Vector& b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
inline Vector CrossProduct(const Vector& a, const Vector& b) {
    Vector c;
    c[0] = a[1] * b[2] - a[2] * b[1];
    c[1] = a[2] * b[0] - a[0] * b[2];
    c[2] = a[0] * b[1] - a[1] * b[0];
    return c;
}
inline double Length(const Vector& v) {
    return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}
