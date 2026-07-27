#pragma once

#include "vector.h"
#include <cmath>
#include <numbers>

enum class RenderMode { kDepth, kNormal };

struct RenderOptions {
    int depth;
    RenderMode mode;
};
