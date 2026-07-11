#pragma once

#include <vector>
#include <cstdint>
#include <stdexcept>
#include <unordered_map>

int64_t CountPairs(const std::vector<int>& data, int x) {
    std::unordered_map<int, int> cnt;
    int64_t ans = 0;
    for (size_t j = 0; j < data.size(); j++) {
        auto it = cnt.find(x - data[j]);
        if (it != cnt.end()) {
            ans += it->second;
        }
        cnt[data[j]]++;
    }
    return ans;
}
