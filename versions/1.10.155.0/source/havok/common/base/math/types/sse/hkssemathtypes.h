#pragma once
#include <emmintrin.h>

struct hkQuadDouble64 {
    __m128d xy;
    __m128d zw;
};

struct hkQuadUlong {
    __m128i xy;
    __m128i zw;
};
