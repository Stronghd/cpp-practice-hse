#pragma once

#include <cstddef>

template <class Functor>
class ReverseUnaryFunctor {
private:
    Functor f;

public:
    ReverseUnaryFunctor(Functor fnc) {
        f = fnc;
    }

    template <class T>
    bool operator()(T a) {
        return !f(a);
    }
};

template <class Functor>
class ReverseBinaryFunctor {
private:
    Functor f;

public:
    ReverseBinaryFunctor(Functor fnc) {
        f = fnc;
    }
    template <class T>
    bool operator()(T a, T b) {
        return f(b, a);
    }
};

auto MakeReverseUnaryFunctor(auto functor) {
    return ReverseUnaryFunctor{functor};
}

auto MakeReverseBinaryFunctor(auto functor) {
    return ReverseBinaryFunctor{functor};
}

struct cmp {
    size_t* cnt_ptr;
    cmp(size_t* ptr) {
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
    sort(first, last, cmp(&count));
    return count;
}
