#pragma once
#include <emmintrin.h>

struct hkQuadDouble64 {
    __m128d xy;  // 0x0
    __m128d zw;  // 0x10
};

struct hkQuadUlong {
    __m128i xy;  // 0x0
    __m128i zw;  // 0x10
};
