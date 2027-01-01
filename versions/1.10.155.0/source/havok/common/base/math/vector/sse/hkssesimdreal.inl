#pragma once
#include <xmmintrin.h>

class hkFloat16;
class hkHalf;
class hkSimdFloat32;

namespace hkSimdReal_AdvancedInterface {

template <int T, int U>
struct unrollf_setReciprocal {
    static void apply(__m128 & self, const hkSimdFloat32 & a);
};

template <int T, int U>
struct unrollf_sqrt {
    static __m128 apply(const hkSimdFloat32 & self);
};

template <int T, int U>
struct unrollf_sqrtInverse {
    static __m128 apply(const hkSimdFloat32 & self);
};

template <int T>
struct unrollf_load {
    static void apply(__m128 & self, const float * p);
};

template <int T>
struct unrollf_load_D {
    static void apply(__m128 &, const double *);
};

template <int T>
struct unrollf_loadH {
    static void apply(__m128 &, const hkHalf *);
};

template <int T>
struct unrollf_loadF16 {
    static void apply(__m128 &, const hkFloat16 *);
};

template <int T>
struct unrollf_store {
    static void apply(const __m128 & self, float * p);
};

template <int T>
struct unrollf_store_D {
    static void apply(const __m128 &, double *);
};

template <int T, int U>
struct unrollf_storeH {
    static void apply(const __m128 &, hkHalf *);
};

}  // namespace hkSimdReal_AdvancedInterface
