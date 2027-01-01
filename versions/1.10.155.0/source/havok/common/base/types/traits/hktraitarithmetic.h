#pragma once

namespace hkTrait {

template <int N, int M>
struct MatchingIntType {
    typedef short IntType;
};

template <int N>
struct GreatestPowerOfTwoDivisor {
};

}  // namespace hkTrait
