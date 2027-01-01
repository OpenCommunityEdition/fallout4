#pragma once
// The part of bscoremath.h that depends on the platform. Included at its end.
#include "bscore/bscoretypes.h"

#include <DirectXMath.h>
#include <intrin.h>
#include <math.h>
#include <stdlib.h>

// The atomic functions. Increment and Decrement return the new value, all others the old one.

inline int BSAtomicIncrement(int &arValue) { return _InterlockedIncrement((volatile long *)&arValue); }
inline int BSAtomicDecrement(int &arValue) { return _InterlockedDecrement((volatile long *)&arValue); }
inline int BSAtomicAssign(int &arValue, int aNew) { return _InterlockedExchange((volatile long *)&arValue, aNew); }

inline int BSAtomicCompareExchange(int *apValue, int aExpected, int aNew) {
    return _InterlockedCompareExchange((volatile long *)apValue, aNew, aExpected);
}

inline int BSAtomicOr(int *apValue, int aBits) {
    _m_prefetchw(apValue);
    for (;;) {
        int old = *apValue;
        if (BSAtomicCompareExchange(apValue, old, old | aBits) == old)
            return old;
    }
}

inline int BSAtomicAnd(int *apValue, int aBits) {
    _m_prefetchw(apValue);
    for (;;) {
        int old = *apValue;
        if (BSAtomicCompareExchange(apValue, old, old & aBits) == old)
            return old;
    }
}

inline int BSAtomicAdd(int *apValue, int aOther) {
    int current = *apValue;
    int old;
    do {
        old = current;
        current = BSAtomicCompareExchange(apValue, old, old + aOther);
    } while (current != old);
    return current;
}

inline int BSAtomicSubtract(int *apValue, int aOther) {
    int current = *apValue;
    int old;
    do {
        old = current;
        current = BSAtomicCompareExchange(apValue, old, old - aOther);
    } while (current != old);
    return current;
}

inline int BSAtomicIncrement(int volatile &arValue) { return _InterlockedIncrement((volatile long *)&arValue); }
inline int BSAtomicDecrement(int volatile &arValue) { return _InterlockedDecrement((volatile long *)&arValue); }
inline int BSAtomicAssign(int volatile &arValue, int aNew) { return _InterlockedExchange((volatile long *)&arValue, aNew); }

inline int BSAtomicCompareExchange(int volatile *apValue, int aExpected, int aNew) {
    return _InterlockedCompareExchange((volatile long *)apValue, aNew, aExpected);
}

inline int BSAtomicOr(int volatile *apValue, int aBits) {
    _m_prefetchw(apValue);
    for (;;) {
        int old = *apValue;
        if (BSAtomicCompareExchange(apValue, old, old | aBits) == old)
            return old;
    }
}

inline int BSAtomicAnd(int volatile *apValue, int aBits) {
    _m_prefetchw(apValue);
    for (;;) {
        int old = *apValue;
        if (BSAtomicCompareExchange(apValue, old, old & aBits) == old)
            return old;
    }
}

inline int BSAtomicAdd(int volatile *apValue, int aOther) {
    int current = *apValue;
    int old;
    do {
        old = current;
        current = BSAtomicCompareExchange(apValue, old, old + aOther);
    } while (current != old);
    return current;
}

inline int BSAtomicSubtract(int volatile *apValue, int aOther) {
    int current = *apValue;
    int old;
    do {
        old = current;
        current = BSAtomicCompareExchange(apValue, old, old - aOther);
    } while (current != old);
    return current;
}

inline unsigned int BSAtomicIncrement(unsigned int &arValue) { return _InterlockedIncrement((volatile long *)&arValue); }
inline unsigned int BSAtomicDecrement(unsigned int &arValue) { return _InterlockedDecrement((volatile long *)&arValue); }
inline unsigned int BSAtomicAssign(unsigned int &arValue, unsigned int aNew) { return _InterlockedExchange((volatile long *)&arValue, aNew); }

inline unsigned int BSAtomicCompareExchange(unsigned int *apValue, unsigned int aExpected, unsigned int aNew) {
    return _InterlockedCompareExchange((volatile long *)apValue, aNew, aExpected);
}

inline unsigned int BSAtomicOr(unsigned int *apValue, unsigned int aBits) {
    _m_prefetchw(apValue);
    for (;;) {
        unsigned int old = *apValue;
        if (BSAtomicCompareExchange(apValue, old, old | aBits) == old)
            return old;
    }
}

inline unsigned int BSAtomicAnd(unsigned int *apValue, unsigned int aBits) {
    _m_prefetchw(apValue);
    for (;;) {
        unsigned int old = *apValue;
        if (BSAtomicCompareExchange(apValue, old, old & aBits) == old)
            return old;
    }
}

inline unsigned int BSAtomicAdd(unsigned int *apValue, unsigned int aOther) {
    unsigned int current = *apValue;
    unsigned int old;
    do {
        old = current;
        current = BSAtomicCompareExchange(apValue, old, old + aOther);
    } while (current != old);
    return current;
}

inline unsigned int BSAtomicSubtract(unsigned int *apValue, unsigned int aOther) {
    unsigned int current = *apValue;
    unsigned int old;
    do {
        old = current;
        current = BSAtomicCompareExchange(apValue, old, old - aOther);
    } while (current != old);
    return current;
}

inline unsigned int BSAtomicIncrement(unsigned int volatile &arValue) { return _InterlockedIncrement((volatile long *)&arValue); }
inline unsigned int BSAtomicDecrement(unsigned int volatile &arValue) { return _InterlockedDecrement((volatile long *)&arValue); }
inline unsigned int BSAtomicAssign(unsigned int volatile &arValue, unsigned int aNew) { return _InterlockedExchange((volatile long *)&arValue, aNew); }

inline unsigned int BSAtomicCompareExchange(unsigned int volatile *apValue, unsigned int aExpected, unsigned int aNew) {
    return _InterlockedCompareExchange((volatile long *)apValue, aNew, aExpected);
}

inline unsigned int BSAtomicOr(unsigned int volatile *apValue, unsigned int aBits) {
    _m_prefetchw(apValue);
    for (;;) {
        unsigned int old = *apValue;
        if (BSAtomicCompareExchange(apValue, old, old | aBits) == old)
            return old;
    }
}

inline unsigned int BSAtomicAnd(unsigned int volatile *apValue, unsigned int aBits) {
    _m_prefetchw(apValue);
    for (;;) {
        unsigned int old = *apValue;
        if (BSAtomicCompareExchange(apValue, old, old & aBits) == old)
            return old;
    }
}

inline unsigned int BSAtomicAdd(unsigned int volatile *apValue, unsigned int aOther) {
    unsigned int current = *apValue;
    unsigned int old;
    do {
        old = current;
        current = BSAtomicCompareExchange(apValue, old, old + aOther);
    } while (current != old);
    return current;
}

inline unsigned int BSAtomicSubtract(unsigned int volatile *apValue, unsigned int aOther) {
    unsigned int current = *apValue;
    unsigned int old;
    do {
        old = current;
        current = BSAtomicCompareExchange(apValue, old, old - aOther);
    } while (current != old);
    return current;
}

inline __int64 BSAtomicIncrement(__int64 &arValue) { return _InterlockedIncrement64((volatile __int64 *)&arValue); }
inline __int64 BSAtomicDecrement(__int64 &arValue) { return _InterlockedDecrement64((volatile __int64 *)&arValue); }
inline __int64 BSAtomicAssign(__int64 &arValue, __int64 aNew) { return _InterlockedExchange64((volatile __int64 *)&arValue, aNew); }

inline __int64 BSAtomicCompareExchange(__int64 *apValue, __int64 aExpected, __int64 aNew) {
    return _InterlockedCompareExchange64((volatile __int64 *)apValue, aNew, aExpected);
}

inline __int64 BSAtomicAdd(__int64 *apValue, __int64 aOther) {
    return _InterlockedExchangeAdd64((volatile __int64 *)apValue, aOther);
}

inline __int64 BSAtomicSubtract(__int64 *apValue, __int64 aOther) {
    return _InterlockedExchangeAdd64((volatile __int64 *)apValue, -aOther);
}

inline __int64 BSAtomicIncrement(__int64 volatile &arValue) { return _InterlockedIncrement64((volatile __int64 *)&arValue); }
inline __int64 BSAtomicDecrement(__int64 volatile &arValue) { return _InterlockedDecrement64((volatile __int64 *)&arValue); }
inline __int64 BSAtomicAssign(__int64 volatile &arValue, __int64 aNew) { return _InterlockedExchange64((volatile __int64 *)&arValue, aNew); }

inline __int64 BSAtomicCompareExchange(__int64 volatile *apValue, __int64 aExpected, __int64 aNew) {
    return _InterlockedCompareExchange64((volatile __int64 *)apValue, aNew, aExpected);
}

inline __int64 BSAtomicAdd(__int64 volatile *apValue, __int64 aOther) {
    return _InterlockedExchangeAdd64((volatile __int64 *)apValue, aOther);
}

inline __int64 BSAtomicSubtract(__int64 volatile *apValue, __int64 aOther) {
    return _InterlockedExchangeAdd64((volatile __int64 *)apValue, -aOther);
}

inline unsigned __int64 BSAtomicIncrement(unsigned __int64 &arValue) { return _InterlockedIncrement64((volatile __int64 *)&arValue); }
inline unsigned __int64 BSAtomicDecrement(unsigned __int64 &arValue) { return _InterlockedDecrement64((volatile __int64 *)&arValue); }
inline unsigned __int64 BSAtomicAssign(unsigned __int64 &arValue, unsigned __int64 aNew) { return _InterlockedExchange64((volatile __int64 *)&arValue, aNew); }

inline unsigned __int64 BSAtomicCompareExchange(unsigned __int64 *apValue, unsigned __int64 aExpected, unsigned __int64 aNew) {
    return _InterlockedCompareExchange64((volatile __int64 *)apValue, aNew, aExpected);
}

inline unsigned __int64 BSAtomicAdd(unsigned __int64 *apValue, unsigned __int64 aOther) {
    return _InterlockedExchangeAdd64((volatile __int64 *)apValue, aOther);
}

inline unsigned __int64 BSAtomicSubtract(unsigned __int64 *apValue, unsigned __int64 aOther) {
    return _InterlockedExchangeAdd64((volatile __int64 *)apValue, 0 - aOther);
}

inline unsigned __int64 BSAtomicIncrement(unsigned __int64 volatile &arValue) { return _InterlockedIncrement64((volatile __int64 *)&arValue); }
inline unsigned __int64 BSAtomicDecrement(unsigned __int64 volatile &arValue) { return _InterlockedDecrement64((volatile __int64 *)&arValue); }
inline unsigned __int64 BSAtomicAssign(unsigned __int64 volatile &arValue, unsigned __int64 aNew) { return _InterlockedExchange64((volatile __int64 *)&arValue, aNew); }

inline unsigned __int64 BSAtomicCompareExchange(unsigned __int64 volatile *apValue, unsigned __int64 aExpected, unsigned __int64 aNew) {
    return _InterlockedCompareExchange64((volatile __int64 *)apValue, aNew, aExpected);
}

inline unsigned __int64 BSAtomicAdd(unsigned __int64 volatile *apValue, unsigned __int64 aOther) {
    return _InterlockedExchangeAdd64((volatile __int64 *)apValue, aOther);
}

inline unsigned __int64 BSAtomicSubtract(unsigned __int64 volatile *apValue, unsigned __int64 aOther) {
    return _InterlockedExchangeAdd64((volatile __int64 *)apValue, 0 - aOther);
}

template <class T>
inline T BSAbs(T aValue) {
    return T(abs(aValue));
}

inline float BSSqrt(float afValue) { return sqrtf(afValue); }

// 1 / sqrt, to about 0.2%.
inline float BSFastInvSqrt(float afValue) {
    float fHalf = afValue * 0.5f;
    int iBits = *reinterpret_cast<int *>(&afValue);
    iBits = 0x5f3759df - (iBits >> 1);
    float fResult = *reinterpret_cast<float *>(&iBits);
    return fResult * (1.5f - fHalf * fResult * fResult);
}

inline float BSFastSqrt(float afValue) { return afValue * BSFastInvSqrt(afValue); }

inline float BSSin(float afRadians) { return sinf(afRadians); }
inline float BSCos(float afRadians) { return cosf(afRadians); }

// The arc sine and cosine take values a little out of range as the limit.
inline float BSASin(float afValue) {
    if (afValue > -1.0f) {
        if (afValue < 1.0f)
            return asinf(afValue);
        return 1.5707964f;
    }
    return -1.5707964f;
}

inline float BSACos(float afValue) {
    if (afValue > -1.0f) {
        if (afValue < 1.0f)
            return acosf(afValue);
        return 0.0f;
    }
    return 3.1415927f;
}

inline float BSATan(float afValue) { return atanf(afValue); }
inline float BSATan2(float afY, float afX) { return atan2f(afY, afX); }

inline float BSMIN(float a, float b) { return a < b ? a : b; }
inline double BSMIN(double a, double b) { return a < b ? a : b; }
inline int BSMIN(int a, int b) { return a < b ? a : b; }
inline int BSMIN(short a, int b) { return a < b ? a : b; }
inline int BSMIN(int a, short b) { return a < b ? a : b; }
inline int BSMIN(unsigned short a, int b) { return a < b ? a : b; }
inline int BSMIN(int a, unsigned short b) { return a < b ? a : b; }
inline int BSMIN(unsigned char a, int b) { return a < b ? a : b; }
inline int BSMIN(int a, unsigned char b) { return a < b ? a : b; }
inline short BSMIN(short a, short b) { return a < b ? a : b; }
inline char BSMIN(char a, char b) { return a < b ? a : b; }
inline unsigned int BSMIN(unsigned int a, unsigned int b) { return a < b ? a : b; }
inline unsigned int BSMIN(unsigned short a, unsigned int b) { return a < b ? a : b; }
inline unsigned int BSMIN(unsigned int a, unsigned short b) { return a < b ? a : b; }
inline unsigned int BSMIN(unsigned char a, unsigned int b) { return a < b ? a : b; }
inline unsigned int BSMIN(unsigned int a, unsigned char b) { return a < b ? a : b; }
inline unsigned short BSMIN(unsigned short a, unsigned short b) { return a < b ? a : b; }
inline unsigned short BSMIN(unsigned char a, unsigned short b) { return BSMIN(static_cast<unsigned short>(a), b); }
inline unsigned short BSMIN(unsigned short a, unsigned char b) { return a < b ? a : b; }
inline unsigned char BSMIN(unsigned char a, unsigned char b) { return a < b ? a : b; }
inline __int64 BSMIN(__int64 a, __int64 b) { return a < b ? a : b; }
inline unsigned __int64 BSMIN(unsigned __int64 a, unsigned __int64 b) { return a < b ? a : b; }

inline float BSMAX(float a, float b) { return a > b ? a : b; }
inline double BSMAX(double a, double b) { return a > b ? a : b; }
inline int BSMAX(int a, int b) { return a > b ? a : b; }
inline int BSMAX(short a, int b) { return a > b ? a : b; }
inline int BSMAX(int a, short b) { return a > b ? a : b; }
inline int BSMAX(unsigned short a, int b) { return a > b ? a : b; }
inline int BSMAX(int a, unsigned short b) { return a > b ? a : b; }
inline int BSMAX(unsigned char a, int b) { return a > b ? a : b; }
inline int BSMAX(int a, unsigned char b) { return a > b ? a : b; }
inline short BSMAX(short a, short b) { return a > b ? a : b; }
inline char BSMAX(char a, char b) { return a > b ? a : b; }
inline unsigned int BSMAX(unsigned int a, unsigned int b) { return a > b ? a : b; }
inline unsigned int BSMAX(unsigned short a, unsigned int b) { return a > b ? a : b; }
inline unsigned int BSMAX(unsigned int a, unsigned short b) { return a > b ? a : b; }
inline unsigned int BSMAX(unsigned char a, unsigned int b) { return a > b ? a : b; }
inline unsigned int BSMAX(unsigned int a, unsigned char b) { return a > b ? a : b; }
inline unsigned short BSMAX(unsigned short a, unsigned short b) { return a > b ? a : b; }
inline unsigned short BSMAX(unsigned char a, unsigned short b) { return a > b ? a : b; }
inline unsigned short BSMAX(unsigned short a, unsigned char b) { return a > b ? a : b; }
inline unsigned char BSMAX(unsigned char a, unsigned char b) { return a > b ? a : b; }
inline __int64 BSMAX(__int64 a, __int64 b) { return a > b ? a : b; }
inline unsigned __int64 BSMAX(unsigned __int64 a, unsigned __int64 b) { return a > b ? a : b; }

// Takes the parts named in its name: 0 to 3 are those of the first vector, 4 to 7 of the second.
inline __m128 BSVectorPermute0163(const __m128 &arFirst, const __m128 &arSecond) {
    return DirectX::XMVectorPermute<0, 1, 6, 3>(arFirst, arSecond);
}

inline __m128 BSVectorPermute0563(const __m128 &arFirst, const __m128 &arSecond) {
    return DirectX::XMVectorPermute<0, 5, 6, 3>(arFirst, arSecond);
}

inline __m128 BSVectorPermute0127(const __m128 &arFirst, const __m128 &arSecond) {
    return DirectX::XMVectorPermute<0, 1, 2, 7>(arFirst, arSecond);
}

inline __m128 BSVectorPermute0527(const __m128 &arFirst, const __m128 &arSecond) {
    return DirectX::XMVectorPermute<0, 5, 2, 7>(arFirst, arSecond);
}

inline __m128 BSVectorPermute0167(const __m128 &arFirst, const __m128 &arSecond) {
    return DirectX::XMVectorPermute<0, 1, 6, 7>(arFirst, arSecond);
}
