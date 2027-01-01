#pragma once
#include <xmmintrin.h>

class hkFloat16;
class hkHalf;
struct hkQuadDouble64;

namespace hkVector4_AdvancedInterface {

template <int T>
struct unrolld_setSqrtInverseFunc {
    static void apply(__m128 &, const __m128 &);
};

template <int T, int U>
struct unrolld_setSqrt {
    // TODO apply: DEPENDENT apply(hkQuadDouble64 &, const hkVector4d &)
};

template <int T, int U>
struct unrolld_load_D {
    static void apply(hkQuadDouble64 &, const double *);
};

template <int T, int U>
struct unrolld_load {
    static void apply(hkQuadDouble64 &, const float *);
};

template <int T, int U>
struct unrolld_loadH {
    static void apply(hkQuadDouble64 &, const hkHalf *);
};

template <int T, int U>
struct unrolld_loadF16 {
    static void apply(hkQuadDouble64 &, const hkFloat16 *);
};

template <int T, int U, int V>
struct unrolld_storeH {
    static void apply(const hkQuadDouble64 &, hkHalf *);
};

}  // namespace hkVector4_AdvancedInterface
