#pragma once
#include "bscore/memorymanager.h"

template <int T>
struct BSIntToType {
};

namespace BSContainer {

enum ForEachResult {
    Stop,
    Continue,
    SkipChildren,
};

}  // namespace BSContainer
