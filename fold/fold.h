#pragma once

#include <vector>
#include <cstddef>

struct Sum {
    template <class num>
    num operator()(num a, num b) {
        return a + b;
    }
};

struct Prod {
    template <class num>
    num operator()(num a, num b) {
        return a * b;
    }
};

struct Concat {
    template <class T>
    std::vector<T> operator()(std::vector<T> a, const std::vector<T>& b) {
        a.insert(a.end(), b.begin(), b.end());
        return a;
    }
};

struct Length {
    size_t* ptr;

    Length(size_t* n_ptr) {
        ptr = n_ptr;
    }
    template <class T>
    T operator()(T a, T) {
        (*ptr)++;
        return a;
    }
};

template <class Iterator, class T, class BinaryOp>
T Fold(Iterator first, Iterator last, T init, BinaryOp func) {
    while (first != last) {
        init = func(init, *first);
        ++first;
    }
    return init;
}
