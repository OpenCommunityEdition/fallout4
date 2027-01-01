#include "bscore/bsrandom.h"

inline float NiAbs(float fValue) {
    return fabsf(fValue);
}

inline float NiACos(float fValue) {
    if (fValue > -1.0f) {
        if (fValue < 1.0f) {
            return acosf(fValue);
        }

        return 0.0f;
    }

    return NI_PI;
}

inline float NiASin(float fValue) {
    if (fValue > -1.0f) {
        if (fValue < 1.0f) {
            return asinf(fValue);
        }

        return NI_HALF_PI;
    }

    return -NI_HALF_PI;
}

inline float NiATan(float fValue) {
    return atanf(fValue);
}

inline float NiATan2(float fY, float fX) {
    return atan2f(fY, fX);
}

inline float NiCos(float fValue) {
    return cosf(fValue);
}

inline float NiExp(float fValue) {
    return expf(fValue);
}

inline float NiFloor(float fValue) {
    return floorf(fValue);
}

inline float NiFmod(float fValue1, float fValue2) {
    return fmodf(fValue1, fValue2);
}

inline float NiSign(float fValue) {
    if (fValue > 0.0f) {
        return 1.0f;
    }

    if (fValue < 0.0f) {
        return -1.0f;
    }

    return 0.0f;
}

inline float NiSin(float fValue) {
    return sinf(fValue);
}

inline void NiSinCos(float fRadians, float &fSin, float &fCos) {
    fSin = sinf(fRadians);
    fCos = cosf(fRadians);
}

inline float NiSqrt(float fValue) {
    return sqrtf(fValue);
}

inline float NiMin(float fValue1, float fValue2) {
    return fValue1 < fValue2 ? fValue1 : fValue2;
}

inline float NiMax(float fValue1, float fValue2) {
    return fValue1 > fValue2 ? fValue1 : fValue2;
}

inline int NiMin(int iValue1, int iValue2) {
    return iValue1 < iValue2 ? iValue1 : iValue2;
}

inline int NiMax(int iValue1, int iValue2) {
    return iValue1 > iValue2 ? iValue1 : iValue2;
}

inline unsigned int NiMin(unsigned int uiValue1, unsigned int uiValue2) {
    return uiValue1 < uiValue2 ? uiValue1 : uiValue2;
}

inline int NiRand() {
    return BSRandom::UnsignedInt(0xFFFFFFFF);
}

inline float NiUnitRandom() {
    return BSRandom::Float0To1();
}

inline float NiSymmetricRandom() {
    return BSRandom::Float(-1.0f, 1.0f);
}

// The first guess comes from the bits of the number, and one step of Newton's method makes it better.
inline float NiFastInvSqrt(float fValue) {
    float fHalfValue = 0.5f * fValue;
    int iBits = *(int *)&fValue;
    iBits = 0x5F3759DF - (iBits >> 1);
    fValue = *(float *)&iBits;
    return fValue * (1.5f - fHalfValue * fValue * fValue);
}

inline float NiFastSqrt(float fValue) {
    return fValue * NiFastInvSqrt(fValue);
}
