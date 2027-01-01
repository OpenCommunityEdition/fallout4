#pragma once
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"

inline void hkString::memCpy4(void *dst, const void *src, int numWords) {
    const unsigned int *s = static_cast<const unsigned int *>(src);
    unsigned int *d = static_cast<unsigned int *>(dst);
    for (int i = 0; i < numWords; ++i) {
        *d = *s;
        ++s;
        ++d;
    }
}

inline void hkString::memCpy16(void *dst, const void *src, int numQuads) {
    const float *s = static_cast<const float *>(src);
    float *d = static_cast<float *>(dst);
    for (; numQuads; --numQuads) {
        _mm_store_ps(d, _mm_load_ps(s));
        s += 4;
        d += 4;
    }
}

inline void hkString::memCpy16NonEmpty(void *dst, const void *src, int numQuads) {
    const float *s = static_cast<const float *>(src);
    float *d = static_cast<float *>(dst);
    do {
        _mm_store_ps(d, _mm_load_ps(s));
        s += 4;
        d += 4;
    } while (--numQuads > 0);
}

template <int SIZE>
inline void hkString::memCpy16(void *dst, const void *src) {
    memCpy16NonEmpty(dst, src, SIZE >> 4);
}

template <>
inline void hkString::memCpy16<32>(void *dst, const void *src) {
    float *d = static_cast<float *>(dst);
    const float *s = static_cast<const float *>(src);
    __m128 q0 = _mm_load_ps(s);
    __m128 q1 = _mm_load_ps(s + 4);
    _mm_store_ps(d, q0);
    _mm_store_ps(d + 4, q1);
}

template <>
inline void hkString::memCpy16<64>(void *dst, const void *src) {
    float *d = static_cast<float *>(dst);
    const float *s = static_cast<const float *>(src);
    __m128 q0 = _mm_load_ps(s);
    __m128 q1 = _mm_load_ps(s + 4);
    __m128 q2 = _mm_load_ps(s + 8);
    __m128 q3 = _mm_load_ps(s + 12);
    _mm_store_ps(d + 4, q1);
    _mm_store_ps(d + 8, q2);
    _mm_store_ps(d, q0);
    _mm_store_ps(d + 12, q3);
}

inline void hkString::memSet4(void *dst, int value, int numWords) {
    unsigned int *d = static_cast<unsigned int *>(dst);
    for (int i = numWords - 1; i >= 0; --i) {
        *d++ = value;
    }
}

inline void hkString::memClear16(void *dst, int numQuads) {
    hkVector4f zero = hkVector4f::getZero();
    hkVector4f *dstQuad = static_cast<hkVector4f *>(dst);
    for (int i = numQuads - 1; i >= 0; i--) {
        *(dstQuad++) = zero;
    }
}

template <int SIZE>
inline void hkString::memSet16(void *dst, const void *__restrict value) {
    float *d = static_cast<float *>(dst);
    const __m128 q = _mm_load_ps(static_cast<const float *>(value));
    for (int i = 0; i < SIZE >> 4; ++i) {
        _mm_store_ps(d + 4 * i, q);
    }
}

inline void hkString::memSet16(void *dst, const void *value, int numQuads) {
    __m128 *d = static_cast<__m128 *>(dst);
    const __m128 q = _mm_load_ps(static_cast<const float *>(value));
    for (int i = numQuads - 1; i >= 0; --i) {
        *d++ = q;
    }
}

inline int hkString::memCmpUint32(const unsigned int *buf1, const unsigned int *buf2, int numWords) {
    for (int i = 0; i < numWords; ++i) {
        if (buf1[i] != buf2[i]) {
            return buf1[i] < buf2[i] ? -1 : 1;
        }
    }
    return 0;
}
