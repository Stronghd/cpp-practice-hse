#pragma once

#include <string>
#include <algorithm>
#include <stdexcept>

std::string LongSum(const std::string& a, const std::string& b) {
    std::string result;
    int c = 0;
    int i = a.size() - 1, j = b.size() - 1;
    while (i >= 0 || j >= 0 || c > 0) {
        int a_dig = 0, b_dig = 0;
        if (i >= 0) {
            a_dig = a[i] - '0';
        }
        if (j >= 0) {
            b_dig = b[j] - '0';
        }
        int sum = a_dig + b_dig + c;
        c = sum / 10;
        result += (sum % 10) + '0';
        i--;
        j--;
    }
    while (result.size() > 1 && result.back() == '0') {
        result.pop_back();
    }
    std::reverse(result.begin(), result.end());
    return result;
}
