#pragma once
#include <float.h>
#include <math.h>

const float NI_PI = 3.1415926535897932f;
const float NI_TWO_PI = 2.0f * NI_PI;
const float NI_HALF_PI = 0.5f * NI_PI;
const float NI_INFINITY = FLT_MAX;

const unsigned int NI_TRIG_TABLE_SIZE = 512;
extern float s_fSinTableA[NI_TRIG_TABLE_SIZE];
extern float s_fCosTableA[NI_TRIG_TABLE_SIZE];

// The fast forms read the angle from a table of 512 entries.
inline float NiCosQ(float fRadians) {
    int iIndex = (int)(fRadians * (NI_TRIG_TABLE_SIZE / NI_TWO_PI)) & (NI_TRIG_TABLE_SIZE - 1);
    return s_fCosTableA[iIndex];
}

inline float NiSinQ(float fRadians) {
    int iIndex = (int)(fRadians * (NI_TRIG_TABLE_SIZE / NI_TWO_PI)) & (NI_TRIG_TABLE_SIZE - 1);
    return s_fSinTableA[iIndex];
}

inline void NiSinCosQ(float fRadians, float &fSin, float &fCos) {
    int iIndex = (int)(fRadians * (NI_TRIG_TABLE_SIZE / NI_TWO_PI)) & (NI_TRIG_TABLE_SIZE - 1);
    fSin = s_fSinTableA[iIndex];
    fCos = s_fCosTableA[iIndex];
}

#include "gamebryo/corelibs/nimain/win32/nimath.inl"
