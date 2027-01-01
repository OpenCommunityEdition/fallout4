#pragma once
#include <emmintrin.h>

class hkSimdDouble64;

namespace hkSimdReal_AdvancedInterface {

template <int T, int U>
struct unrolld_setReciprocal {
    static void apply(__m128d &, const hkSimdDouble64 &);
};

template <int T, int U>
struct unrolld_setDiv {
    static void apply(__m128d &, const hkSimdDouble64 &, const hkSimdDouble64 &);
};

template <int T, int U>
struct unrolld_sqrt {
    static __m128d apply(const hkSimdDouble64 &);
};

template <int T, int U>
struct unrolld_sqrtInverse {
    static __m128d apply(const hkSimdDouble64 &);
};

}  // namespace hkSimdReal_AdvancedInterface
