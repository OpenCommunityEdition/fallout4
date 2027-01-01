#pragma once
#include <emmintrin.h>

namespace hkIntVector_AdvancedInterface {

template <int N, int M>
struct unrollU32_load {
    static void apply(__m128i &self, const unsigned int *p);
};

template <int N, int M>
struct unrollU32_store {
    static void apply(const __m128i &self, unsigned int *p);
};

}  // namespace hkIntVector_AdvancedInterface
