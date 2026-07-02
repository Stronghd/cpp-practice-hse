#pragma once

#include <stdexcept>

template <class Iterator, class T>
Iterator FindLast(Iterator first, Iterator last, const T& value) {
    Iterator f_last = last;
    while (last != first) {
        --last;
        if (*last == value) {
            return last;
        }
    }
    return f_last;
}
