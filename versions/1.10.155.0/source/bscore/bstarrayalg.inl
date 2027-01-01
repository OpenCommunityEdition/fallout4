#pragma once

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T & arP0, const T & arP1) const;
};
