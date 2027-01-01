#pragma once
#include <emmintrin.h>
#include <math.h>
#include "havok/common/base/types/hkbasetypes.h"

class hkVector4f;

extern const unsigned char hkMath_g_popcount_table8[];

namespace hkMath {

namespace FallbackImpl {

template <class T>
struct TypesForQuadType {
    typedef hkVector4f VType;
    typedef float RType;
};

}  // namespace FallbackImpl

template <int N>
struct Log2 {
};

template <class T>
static __forceinline T abs(T x) {
    return x < 0 ? -x : x;
}

template <>
__forceinline float abs<float>(float x);

static __forceinline float pow(float r, float s) {
    return powf(r, s);
}

static __forceinline float atan2(float y, float x) {
    return atan2f(y, x);
}

template <class T>
static __forceinline T square(T t) {
    return t * t;
}

template <class T>
static __forceinline T _max2(T x, T y) {
    return x > y ? x : y;
}

template <class T>
static __forceinline T _min2(T x, T y) {
    return x < y ? x : y;
}

static __forceinline bool isFinite(float r) {
    union {
        float f;
        unsigned int i;
    } u;
    u.f = r;
    return (u.i & 0x7f800000) != 0x7f800000;
}

static __forceinline float fselectGreaterEqualZero(float testVar, float ifTrue, float ifFalse) {
    return testVar >= 0.0f ? ifTrue : ifFalse;
}

// low <= x < high
static __forceinline unsigned int intInRange(int x, int low, int high) {
    return (low <= x) & (x < high);
}

static __forceinline int countBitsSet8(int v) {
    return hkMath_g_popcount_table8[v];
}

}  // namespace hkMath

#include "havok/common/base/math/functions/sse/hkssemathfuncs.inl"

namespace hkMath {

template <>
__forceinline float abs<float>(float x) {
    return fabs(x);
}

// The number of zeros below the lowest bit.
template <class T>
__forceinline int countTrailingZeros(T x);

template <>
__forceinline int countTrailingZeros<unsigned int>(unsigned int x) {
    return countBitsSet((x & (0 - x)) - 1);
}

template <>
__forceinline int countTrailingZeros<unsigned __int64>(unsigned __int64 x) {
    const int low = countTrailingZeros(static_cast<unsigned int>(x));
    const int high = countTrailingZeros(static_cast<unsigned int>(x >> 32));
    return low < 32 ? low : high + 32;
}

// The number of zeros above the highest bit.
template <class T>
__forceinline int countLeadingZeros(T x);

template <>
__forceinline int countLeadingZeros<unsigned int>(unsigned int x) {
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    return 32 - countBitsSet(x);
}

template <>
__forceinline int countLeadingZeros<int>(int x) {
    return countLeadingZeros<unsigned int>(x);
}

template <>
__forceinline int countLeadingZeros<unsigned __int64>(unsigned __int64 x) {
    const int low = countLeadingZeros(static_cast<unsigned int>(x));
    const int high = countLeadingZeros(static_cast<unsigned int>(x >> 32));
    return high < 32 ? high : low + 32;
}

template <class T>
inline T greatestCommonDivisor(T a, T b) {
    if (a == 0) {
        return b;
    }
    if (b == 0) {
        return a;
    }
    const int shiftA = countTrailingZeros(a);
    const int shiftB = countTrailingZeros(b);
    const int shift = shiftA < shiftB ? shiftA : shiftB;
    a >>= shiftA;
    b >>= shift;
    do {
        b >>= countTrailingZeros(b);
        if (b < a) {
            const T diff = a - b;
            a = b;
            b = diff;
        } else {
            b -= a;
        }
    } while (b != 0);
    return a << shift;
}

template <class T>
__forceinline void swap(T &one, T &two) {
    T tmp = one;
    one = two;
    two = tmp;
}

}  // namespace hkMath
