#pragma once
#include <xmmintrin.h>

class hkVector4d;
struct hkQuadDouble64;

namespace hkVector4_AdvancedInterface {

template <int T>
struct unrolld_setReciprocalFunc {
    static void apply(__m128 &, const __m128 &);
};

template <int T, int U>
struct unrolld_setReciprocal {
    static void apply(hkQuadDouble64 &, const hkVector4d &);
};

template <int T, int U>
struct unrolld_setDiv {
    static void apply(hkQuadDouble64 &, const hkVector4d &, const hkVector4d &);
};

template <int T, int U>
struct unrolld_setSqrtInverse {
    static void apply(hkQuadDouble64 &, const hkVector4d &);
};

template <int T, int U>
struct unrolld_store {
    static void apply(const hkQuadDouble64 &, float *);
};

template <int T, int U>
struct unrolld_store_D {
    static void apply(const hkQuadDouble64 &, double *);
};

}  // namespace hkVector4_AdvancedInterface
