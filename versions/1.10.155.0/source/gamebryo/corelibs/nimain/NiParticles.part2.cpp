#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <cmath>

// @f4 0x141bb7100
// NiParticles::ComputeParticleDistanceFadeSettings   niparticles.cpp:244
namespace f4m_141bb7110 {
// src: PC_PDB_2019 (NiParticles, 0x170 bytes; only the fade distances are needed here)
class NiParticles
{
public:
    float ComputeParticleDistanceFadeSettings(const NiPoint3& aCameraPos, const NiPoint3& aParticlePos) const;

    unsigned char pad_0000[0x168];   // BSGeometry base and the particle data pointer
    unsigned short sFarFadeBegin;    // +0x168
    unsigned short sFarFadeEnd;      // +0x16a
    unsigned short sNearFadeBegin;   // +0x16c
    unsigned short sNearFadeEnd;     // +0x16e
};

// NiParticles::ComputeParticleDistanceFadeSettings: the particles' opacity (0 to 1) at the camera's distance, from the
// near and far fade distances (a far fade only applies when sFarFadeEnd is set).
// src: PC_PDB_2019 0x141bb7110
float NiParticles::ComputeParticleDistanceFadeSettings(const NiPoint3& aCameraPos, const NiPoint3& aParticlePos) const
{
    float fDX = aCameraPos.x - aParticlePos.x;
    float fDY = aCameraPos.y - aParticlePos.y;
    float fDZ = aCameraPos.z - aParticlePos.z;
    float fDistanceSq = fDX * fDX;
    fDistanceSq += fDY * fDY;
    fDistanceSq += fDZ * fDZ;
    float fDistance = sqrtf(fDistanceSq);

    float fFarFadeBegin = sFarFadeBegin;
    float fFarFadeEnd = sFarFadeEnd;
    float fNearFadeBegin = sNearFadeBegin;
    float fNearFadeEnd = sNearFadeEnd;

    float fFade = 1.0f;
    if ((fDistance >= fFarFadeBegin && fFarFadeEnd > 0.0f) || !(fDistance > fNearFadeEnd))
        fFade = 0.0f;
    else if (fDistance >= fFarFadeEnd && fFarFadeEnd > 0.0f)
        fFade -= (fDistance - fFarFadeEnd) / (fFarFadeBegin - fFarFadeEnd);
    else if (!(fDistance > fNearFadeBegin))
        fFade = (fDistance - fNearFadeEnd) / (fNearFadeBegin - fNearFadeEnd);
    return fFade;
}
}   // namespace f4m_141bb7110

// @f4 0x142aef340
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142aef350 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142aef350

// @f4 0x142aef360
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142aef370 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142aef370
