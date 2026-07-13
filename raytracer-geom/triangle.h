#pragma once

#include "vector.h"

#include <cstddef>

class Triangle {
public:
    Triangle(const Vector& a, const Vector& b, const Vector& c) : a_(a), b_(b), c_(c) {
    }

    const Vector& operator[](size_t ind) const {
        if (ind == 0) {
            return a_;
        } else if (ind == 1) {
            return b_;
        } else {
            return c_;
        }
    }
    double Area() const {
        return 0.5 * Length(CrossProduct(b_ - a_, c_ - a_));
    }

private:
    Vector a_;
    Vector b_;
    Vector c_;
};
