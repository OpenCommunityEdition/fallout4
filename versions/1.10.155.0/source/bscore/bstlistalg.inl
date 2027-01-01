#pragma once

template <class T, class U>
struct ListEqualFunctor {
    bool operator()(const T &arOne, const U &arTwo) const { return arOne == arTwo; }
};
