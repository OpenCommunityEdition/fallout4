#pragma once
#include <xmmintrin.h>

class hkSimdFloat32;

namespace hkSimdReal_AdvancedInterface {

template <int T, int U>
struct unrollf_setDiv {
    static void apply(__m128 & self, const hkSimdFloat32 & a, const hkSimdFloat32 & b);
};

}  // namespace hkSimdReal_AdvancedInterface
