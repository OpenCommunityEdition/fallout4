#pragma once
#include <xmmintrin.h>

class hkFloat16;
class hkHalf;
class hkVector4d;
struct hkQuadDouble64;

namespace hkVector4_AdvancedInterface {

template <int N>
struct unrolld_setReciprocalFunc {
    static void apply(__m128 &, const __m128 &);
};

template <int N, int M>
struct unrolld_setReciprocal {
    static void apply(hkQuadDouble64 &, const hkVector4d &);
};

template <int N, int M>
struct unrolld_setDiv {
    static void apply(hkQuadDouble64 &, const hkVector4d &, const hkVector4d &);
};

template <int N>
struct unrolld_setSqrtInverseFunc {
    static void apply(__m128 &, const __m128 &);
};

template <int N, int M>
struct unrolld_setSqrt {
    static void apply(hkQuadDouble64 &, const hkVector4d &);
};

template <int N, int M>
struct unrolld_setSqrtInverse {
    static void apply(hkQuadDouble64 &, const hkVector4d &);
};

template <int N, int M>
struct unrolld_load_D {
    static void apply(hkQuadDouble64 &, const double *);
};

template <int N, int M>
struct unrolld_load {
    static void apply(hkQuadDouble64 &, const float *);
};

template <int N, int M>
struct unrolld_loadH {
    static void apply(hkQuadDouble64 &, const hkHalf *);
};

template <int N, int M>
struct unrolld_loadF16 {
    static void apply(hkQuadDouble64 &, const hkFloat16 *);
};

template <int N, int M>
struct unrolld_store {
    static void apply(const hkQuadDouble64 &, float *);
};

template <int N, int M>
struct unrolld_store_D {
    static void apply(const hkQuadDouble64 &, double *);
};

template <int N, int M, int K>
struct unrolld_storeH {
    static void apply(const hkQuadDouble64 &, hkHalf *);
};

}  // namespace hkVector4_AdvancedInterface
