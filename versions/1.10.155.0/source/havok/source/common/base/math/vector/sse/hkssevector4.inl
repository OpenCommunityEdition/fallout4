#pragma once
#include <xmmintrin.h>

class hkVector4f;

namespace hkVector4_AdvancedInterface {

template <int T, int U>
struct unrollf_setReciprocal {
    static void apply(__m128 & self, const hkVector4f & a);
};

template <int T, int U>
struct unrollf_setDiv {
    static void apply(__m128 & self, const hkVector4f & a, const hkVector4f & b);
};

template <int T, int U>
struct unrollf_load_D {
    static void apply(__m128 &, const double *);
};

template <int T, int U>
struct unrollf_store_D {
    static void apply(const __m128 &, double *);
};

}  // namespace hkVector4_AdvancedInterface
