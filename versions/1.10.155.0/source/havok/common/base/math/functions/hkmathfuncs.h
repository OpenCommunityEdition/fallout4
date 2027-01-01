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

static __forceinline __int64 abs(__int64 x) {
    return x < 0 ? -x : x;
}

static __forceinline int abs(int x) {
    return x < 0 ? -x : x;
}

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

template <class T>
__forceinline void swap(T &one, T &two) {
    T tmp = one;
    one = two;
    two = tmp;
}

}  // namespace hkMath

#include "havok/common/base/math/functions/sse/hkssemathfuncs.inl"
