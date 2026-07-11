#pragma once

#include <utility>

template <class It, class Pred>
std::pair<It, It> GetLongestSubsequence(It first, It last, Pred pred) {
    if (first == last) {
        return {last, last};
    }
    It i = first;
    ++i;
    if (i == last) {
        return {last, last};
    }

    It max_beg = last, max_end = last;
    int max_len = 0;

    It cur_beg = first, cur_end = first;
    int cur_len = 1;

    while (i != last) {
        if (pred(*cur_end, *i)) {
            cur_len++;
        } else {
            if (cur_len >= 2 && cur_len > max_len) {
                max_len = cur_len;
                max_beg = cur_beg;
                max_end = i;
            }
            cur_beg = i;
            cur_len = 1;
        }
        ++cur_end;
        ++i;
    }
    if (cur_len >= 2 && cur_len > max_len) {
        max_len = cur_len;
        max_beg = cur_beg;
        max_end = i;
    }
    if (max_len < 2) {
        return {last, last};
    }
    return {max_beg, max_end};
}
