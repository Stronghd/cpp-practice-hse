#pragma once

#include <stdexcept>

int BinPow(int a, int64_t b, int c) {
    if (c == 1) {
        return 0;
    }
    int64_t res = 1;
    int64_t cur_a = a % c;
    while (b > 0) {
        if (b & 1) {
            res = (res * cur_a) % c;
        }
        b >>= 1;
        cur_a = (cur_a * cur_a) % c;
    }
    return static_cast<int>(res);
}
