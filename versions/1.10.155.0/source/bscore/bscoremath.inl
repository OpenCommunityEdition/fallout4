#pragma once
// The inline functions of bscoremath.h. Included at its end.
#include "bscore/bscoremath.h"

#include <math.h>

inline float BSRoundToNearest(float afValue, float afMultiple) {
    float fCount = afValue / afMultiple;
    int iCount = static_cast<int>(fCount);
    return (iCount + (fCount - iCount >= 0.5f ? 1 : 0)) * afMultiple;
}

template <class T>
inline void BSClamp(T &arValue, T aMin, T aMax) {
    if (arValue > aMax)
        arValue = aMax;
    else if (arValue < aMin)
        arValue = aMin;
}

template <class T>
inline T BSLimit(T aValue, T aMin, T aMax) {
    if (aValue > aMax)
        return aMax;
    if (aValue < aMin)
        return aMin;
    return aValue;
}

// Brings a value into a range as if the range was repeated. With integers, aMax itself is out of it.
inline void BSWrap(int &arValue, int aMin, int aMax) {
    if (aMin < aMax) {
        if (arValue < aMin)
            arValue = aMax - (aMin - arValue - 1) % (aMax - aMin) - 1;
        else if (arValue >= aMax)
            arValue = (arValue - aMin) % (aMax - aMin) + aMin;
    }
}

inline void BSWrap(unsigned int &arValue, unsigned int aMin, unsigned int aMax) {
    if (aMin < aMax) {
        if (arValue < aMin)
            arValue = aMax - (aMin - arValue - 1) % (aMax - aMin) - 1;
        else if (arValue >= aMax)
            arValue = (arValue - aMin) % (aMax - aMin) + aMin;
    }
}

inline void BSWrap(float &arValue, float aMin, float aMax) {
    if (aMin <= aMax) {
        if (arValue > aMax)
            arValue = fmodf(arValue - aMin, aMax - aMin) + aMin;
        else if (arValue < aMin)
            arValue = fmodf(arValue - aMin, aMax - aMin) + aMax;
    }
}

// For pointers and enumerations.
template <class T>
inline T BSAtomicCompareExchange(volatile T *apValue, T aExpected, T aNew, BSIntToType<4>) {
    return (T)_InterlockedCompareExchange((volatile long *)apValue, (long)aNew, (long)aExpected);
}

template <class T>
inline T BSAtomicCompareExchange(volatile T *apValue, T aExpected, T aNew, BSIntToType<8>) {
    return (T)_InterlockedCompareExchange64((volatile __int64 *)apValue, (__int64)aNew, (__int64)aExpected);
}

template <class T>
inline T BSAtomicCompareExchange(volatile T *apValue, T aExpected, T aNew) {
    return BSAtomicCompareExchange(apValue, aExpected, aNew, BSIntToType<sizeof(T)>());
}

template <class T>
inline T BSPow(T aBase, T aExponent) {
    return pow(aBase, aExponent);
}

// The angle from 0 to a full turn.
inline float ClampAngle(float afAngle) {
    float fAngle = fmodf(afAngle, DEG_360);
    if (fAngle < 0.0f)
        fAngle += DEG_360;
    return fAngle;
}

// The smaller angle between two, which are both from 0 to a full turn. arSign says in which direction it goes: 1, -1, or 0 for the same angle.
inline float GetAngleDelta(float afFrom, float afTo, float &arSign) {
    float fDelta = afTo - afFrom;
    arSign = 0.0f;
    if (fDelta != 0.0f) {
        arSign = 1.0f;
        if (fDelta < 0.0f) {
            if (fDelta > -3.1415927f) {
                fDelta = -fDelta;
                arSign = -1.0f;
            } else {
                fDelta += DEG_360;
            }
        } else if (fDelta > 3.1415927f) {
            fDelta = DEG_360 - fDelta;
            arSign = -1.0f;
        }
    }
    return fDelta;
}

inline float GetAngleDelta(float afFrom, float afTo) {
    float fSign;
    float fDelta = GetAngleDelta(afFrom, afTo, fSign);
    return fDelta * fSign;
}

inline bool BSCloseTo(float afLeft, float afRight, float afTolerance = 0.01f) { return BSAbs(afLeft - afRight) <= afTolerance; }

template <class T>
inline int BSCompare(T aLeft, T aRight) {
    if (aLeft < aRight)
        return -1;
    return aLeft > aRight ? 1 : 0;
}
