#include "f4_common.h"
#include <math.h>
#include <cmath>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141b907a0
// NiMatrix3::ToEulerAnglesXZY   nimatrix3.cpp:859
namespace f4m_141b907b0 {
// src: PC_PDB_2019 0x141b907b0

extern const float NI_HALF_PI_f;

float NiFastATan2(float fA, float fB);

class NiMatrix3 {
public:
    float m_pEntry[3][4];

    bool ToEulerAnglesXZY(float& rfXAngle, float& rfZAngle,
        float& rfYAngle) const;
};

bool NiMatrix3::ToEulerAnglesXZY(float& rfXAngle, float& rfZAngle,
    float& rfYAngle) const
{
    float fHalfPi = NI_HALF_PI_f;

    float fSinZ = m_pEntry[1][0];
    float fZ;
    if (fSinZ > -1.0f) {
        if (fSinZ < 1.0f) {
            fZ = asinf(fSinZ);
        } else {
            fZ = fHalfPi;
        }
    } else {
        fZ = -fHalfPi;
    }

    rfZAngle = fZ;
    float fX;
    if (fZ < fHalfPi) {
        if (fZ > -fHalfPi) {
            rfXAngle = -NiFastATan2(m_pEntry[1][2], m_pEntry[1][1]);
            rfYAngle = -NiFastATan2(m_pEntry[2][0], m_pEntry[0][0]);
            return true;
        }
        float fB = m_pEntry[2][2];
        float fA = -m_pEntry[0][2];
        fX = NiFastATan2(fA, fB);
    } else {
        float fB = m_pEntry[2][2];
        float fA = -m_pEntry[0][2];
        fX = -NiFastATan2(fA, fB);
    }
    rfYAngle = 0.0f;
    rfXAngle = fX;
    return false;
}
}   // namespace f4m_141b907b0
