#pragma once
#include <xmmintrin.h>

class hkFloat16;
class hkHalf;
class hkVector4f;

namespace hkVector4_AdvancedInterface {

template <int T, int U>
struct unrollf_setSqrt {
    static void apply(__m128 & self, const hkVector4f & a);
};

template <int T, int U>
struct unrollf_setSqrtInverse {
    static void apply(__m128 & self, const hkVector4f & a);
};

template <int T, int U>
struct unrollf_load {
    static void apply(__m128 & self, const float * p);
};

template <int T, int U>
struct unrollf_loadH {
    static void apply(__m128 & self, const hkHalf * p);
};

template <int T, int U>
struct unrollf_loadF16 {
    static void apply(__m128 &, const hkFloat16 *);
};

template <int T, int U>
struct unrollf_store {
    static void apply(const __m128 & self, float * p);
};

template <int T, int U, int V>
struct unrollf_storeH {
    static void apply(const __m128 & self, hkHalf * p);
};

}  // namespace hkVector4_AdvancedInterface
