#pragma once
#include "bscore/bscoretypes.h"

namespace BSContainer {

template <class T>
struct ArrayElementDeleter {
    ArrayElementDeleter();
    // TODO operator(): BSContainer::ForEachResult operator()(DEPENDENT *)
};

template <class T>
struct ArrayDeleteArrayElements {
    // TODO ArrayDeleteArrayElements: DEPENDENT ArrayDeleteArrayElements()
    BSContainer::ForEachResult operator()(T * apThing);
};

}  // namespace BSContainer

template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T & arOne, const U & arTwo) const;
};
