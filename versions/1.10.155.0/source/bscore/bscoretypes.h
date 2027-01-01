#pragma once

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
