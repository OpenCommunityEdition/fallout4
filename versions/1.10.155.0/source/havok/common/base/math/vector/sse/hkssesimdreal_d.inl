#pragma once
#include <emmintrin.h>

class hkSimdDouble64;

namespace hkSimdReal_AdvancedInterface {

template <int N, int M>
struct unrolld_setReciprocal {
    static void apply(__m128d &, const hkSimdDouble64 &);
};

template <int N, int M>
struct unrolld_setDiv {
    static void apply(__m128d &, const hkSimdDouble64 &, const hkSimdDouble64 &);
};

template <int N, int M>
struct unrolld_sqrt {
    static __m128d apply(const hkSimdDouble64 &);
};

template <int N, int M>
struct unrolld_sqrtInverse {
    static __m128d apply(const hkSimdDouble64 &);
};

}  // namespace hkSimdReal_AdvancedInterface
