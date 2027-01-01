#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141e16ea0
// bhkQuadOrientationController::CalculatePitchAndRollImpl   bhkquadorientationcontroller.cpp:348
namespace f4m_141e16eb0 {
// bhkQuadOrientationController::CalculatePitchAndRollImpl  // src: PC_PDB_2019 0x141e16eb0

extern "C" const float DAT_142c846dc;
extern "C" const float DAT_142d3a628;

class bhkCharacterController
{
public:
    char pad0[0x300];
    unsigned int uiFlags;      // 0x300
    char pad1[0x30];
    float fPitchAngle;         // 0x334
    float fRollAngle;          // 0x338
    float fPitchMult;          // 0x33c
};

class bhkQuadOrientationController
{
    // ComputeTiltUsingSupport  // src: PC_PDB_2019
    float ComputeTiltUsingSupport(bhkCharacterController& arCharCon, int indexA, int indexB,
                                  float angle, float mult, float maxAngle);
    // CalculatePitchAndRollImpl  // src: PC_PDB_2019 0x141e16eb0
    virtual void CalculatePitchAndRollImpl(bhkCharacterController& arCharCon);
};

void bhkQuadOrientationController::CalculatePitchAndRollImpl(bhkCharacterController& arCharCon)
{
    unsigned int flags = arCharCon.uiFlags;
    unsigned char pitchFlag = (unsigned char)(flags >> 25);
    bool bCharConStatic = ((flags >> 17) & 1) != 0;

    if ((pitchFlag & 1) != 0)
    {
        float fMult = arCharCon.fPitchMult;
        float fAngle = arCharCon.fPitchAngle;
        float fMaxAngle = DAT_142c846dc;
        arCharCon.fPitchAngle = ComputeTiltUsingSupport(arCharCon, 0, 1, fAngle, fMult, fMaxAngle);
    }
    else if (!bCharConStatic)
    {
        float fPitchAngle = arCharCon.fPitchAngle;
        if (fPitchAngle != 0.0f)
            arCharCon.fPitchAngle = fPitchAngle - fPitchAngle * arCharCon.fPitchMult;
    }

    unsigned char rollFlag = (unsigned char)(arCharCon.uiFlags >> 26);
    if ((rollFlag & 1) != 0)
    {
        float fMult = arCharCon.fPitchMult;
        float fAngle = arCharCon.fRollAngle;
        float fMaxAngle = DAT_142d3a628;
        arCharCon.fRollAngle = ComputeTiltUsingSupport(arCharCon, 2, 3, fAngle, fMult, fMaxAngle);
    }
    else if (!bCharConStatic)
    {
        float fRollAngle = arCharCon.fRollAngle;
        if (fRollAngle != 0.0f)
            arCharCon.fRollAngle = fRollAngle - fRollAngle * arCharCon.fPitchMult;
    }
}
}   // namespace f4m_141e16eb0

// @f4 0x141e17070
// bhkQuadOrientationController::AddSupportHeight   bhkquadorientationcontroller.cpp:385
namespace f4m_141e17080 {
extern const __m128 DAT_142e9a7e0;
extern const float DAT_142c9bdc0;

struct hkVector4f
{
    __m128 m_quad;
};

class bhkQuadOrientationController
{
public:
    virtual void v0();
    char unk08[8];
    hkVector4f SupportQueryPosA_WS[4];
    hkVector4f SupportQueryPosA_BS[4];
    hkVector4f SupportHeight[4];
    unsigned int SupportHeightCount[4];
    void bhkQuadOrientationController_AddSupportHeight(unsigned int aiIndex, const hkVector4f& arvContactPoint);
};

void bhkQuadOrientationController::bhkQuadOrientationController_AddSupportHeight(unsigned int aiIndex, const hkVector4f& arvContactPoint)
{
    __m128 cur = SupportHeight[aiIndex].m_quad;
    __m128 a = _mm_and_ps(DAT_142e9a7e0, cur);
    a = _mm_or_ps(a, _mm_shuffle_ps(a, a, 0x4e));
    a = _mm_or_ps(a, _mm_shuffle_ps(a, a, 0xb1));
    __m128 nv;
    if (_mm_cvtss_f32(a) != DAT_142c9bdc0)
        nv = _mm_add_ps(arvContactPoint.m_quad, cur);
    else
        nv = arvContactPoint.m_quad;
    SupportHeight[aiIndex].m_quad = nv;
    ++SupportHeightCount[aiIndex];
}
}   // namespace f4m_141e17080
