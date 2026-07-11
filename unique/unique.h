#pragma once

#include <vector>
#include <stdexcept>

std::vector<int> Unique(const std::vector<int>& data) {
    if (data.empty()) {
        return data;
    }
    std::vector<int> data_new;
    size_t ptr1 = 0, ptr2 = 0;
    while (ptr2 < data.size()) {
        if (data[ptr1] != data[ptr2]) {
            data_new.push_back(data[ptr1]);
            ptr1 = ptr2;
        }
        ptr2++;
    }
    ptr2--;
    data_new.push_back(data[ptr2]);
    return data_new;
}
