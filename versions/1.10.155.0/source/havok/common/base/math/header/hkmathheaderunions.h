#pragma once
#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/math/types/sse/hkssemathtypes.h"

union hkQuadFloat32Union {
    union {
        float r[4];
        __m128 q;
    };
};

union hkQuadDouble64Union {
    union {
        double r[4];
        hkQuadDouble64 q;
    };
};

union hkQuadIntUnion {
    union {
        int u[4];
        __m128i q;
    };
};

union hkQuadUintUnion {
    union {
        unsigned int u[4];
        __m128i q;
    };
};

union hkQuadShortUnion {
    union {
        short u[8];
        __m128i q;
    };
};

union hkQuadUshortUnion {
    union {
        unsigned short u[8];
        __m128i q;
    };
};

union hkQuadCharUnion {
    union {
        unsigned char u[16];
        __m128i q;
    };
};

union hkQuadUcharUnion {
    union {
        unsigned char u[16];
        __m128i q;
    };
};

union hkIntUnion64 {
    union {
        __int64 i64;
        unsigned __int64 u64;
        int i32[2];
        unsigned int u32[2];
        short i16[4];
        unsigned short u16[4];
        signed char i8[8];
        unsigned char u8[8];
    };
};
