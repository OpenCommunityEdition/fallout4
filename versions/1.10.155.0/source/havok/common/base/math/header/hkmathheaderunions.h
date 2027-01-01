#pragma once
#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/math/types/sse/hkssemathtypes.h"

union hkQuadFloat32Union {
    union {
        float r[4];  // 0x0
        __m128 q;  // 0x0
    };
};

union hkQuadDouble64Union {
    union {
        double r[4];  // 0x0
        hkQuadDouble64 q;  // 0x0
    };
};

union hkQuadIntUnion {
    union {
        int u[4];  // 0x0
        __m128i q;  // 0x0
    };
};

union hkQuadUintUnion {
    union {
        unsigned int u[4];  // 0x0
        __m128i q;  // 0x0
    };
};

union hkQuadShortUnion {
    union {
        short u[8];  // 0x0
        __m128i q;  // 0x0
    };
};

union hkQuadUshortUnion {
    union {
        unsigned short u[8];  // 0x0
        __m128i q;  // 0x0
    };
};

union hkQuadCharUnion {
    union {
        unsigned char u[16];  // 0x0
        __m128i q;  // 0x0
    };
};

union hkQuadUcharUnion {
    union {
        unsigned char u[16];  // 0x0
        __m128i q;  // 0x0
    };
};

union hkIntUnion64 {
    union {
        __int64 i64;  // 0x0
        unsigned __int64 u64;  // 0x0
        int i32[2];  // 0x0
        unsigned int u32[2];  // 0x0
        short i16[4];  // 0x0
        unsigned short u16[4];  // 0x0
        signed char i8[8];  // 0x0
        unsigned char u8[8];  // 0x0
    };
};
