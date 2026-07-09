#pragma once

#include <cstddef>

template <class Functor>
class ReverseUnaryFunctor {
private:
    Functor f_;

public:
    ReverseUnaryFunctor(Functor fnc) {
        f_ = fnc;
    }

    template <class T>
    bool operator()(T a) {
        return !f_(a);
    }
};

template <class Functor>
class ReverseBinaryFunctor {
private:
    Functor f_;

public:
    ReverseBinaryFunctor(Functor fnc) {
        f_ = fnc;
    }
    template <class T>
    bool operator()(T a, T b) {
        return f_(b, a);
    }
};

auto MakeReverseUnaryFunctor(auto functor) {
    return ReverseUnaryFunctor{functor};
}

auto MakeReverseBinaryFunctor(auto functor) {
    return ReverseBinaryFunctor{functor};
}

struct Cmp {
    size_t* cnt_ptr;
    Cmp(size_t* ptr) {
        cnt_ptr = ptr;
    }

    bool operator()(auto& a, auto& b) {
        (*cnt_ptr)++;
        return a < b;
    }
};

template <class Iterator>
size_t ComparisonsCount(Iterator first, Iterator last) {
    size_t count = 0;
    sort(first, last, Cmp(&count));
    return count;
}
