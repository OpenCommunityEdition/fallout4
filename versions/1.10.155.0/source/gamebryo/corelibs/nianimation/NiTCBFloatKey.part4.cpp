#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c52960
// NiTCBFloatKey::Interpolate   nitcbfloatkey.cpp:56
namespace f4m_141c52970 {
struct BlendInputA {
    int unk00;
    float f04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    float f18;
};

struct BlendInputB {
    int unk00;
    float f04;
    int unk08;
    int unk0c;
    int unk10;
    float f14;
};

float NiInterpScalar_TCB(float a, float b, float c, float d, float e);

// Packs fields of two inputs with a pass-through scalar and stores the result.
void NiTCBFloatKey_Interpolate(float value, const BlendInputA* a, const BlendInputB* b, float* out) {
    const float b14 = b->f14;
    const float b4 = b->f04;
    const float a4 = a->f04;
    const float a18 = a->f18;
    *out = NiInterpScalar_TCB(value, a4, a18, b4, b14);
}
}   // namespace f4m_141c52970

// @f4 0x141c52b30
// NiTCBFloatKey::CalculateDVals   nitcbfloatkey.cpp:93
namespace f4m_141c52b40 {
// src: PC_PDB_2019 0x141c52b40 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (member)
class NiAnimationKey
{
public:
    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GetValue)
class NiFloatKey : public NiAnimationKey
{
public:
    float GetValue() const { return m_fValue; }

    float m_fValue;
};

// src: PDB 1.10.155 (base, members, accessors, CalculateDVals and its parameters)
class NiTCBFloatKey : public NiFloatKey
{
public:
    float GetTension() const { return m_fTension; }
    float GetContinuity() const { return m_fContinuity; }
    float GetBias() const { return m_fBias; }

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    float m_fDS;
    float m_fDD;

protected:
    static void CalculateDVals(NiTCBFloatKey& result, float fValSub1, float fValPlus1, float fPreLen, float fNextLen);
};

// The key's outgoing and incoming tangents from the values of its neighbours: the differences to the previous and the
// next value, weighted by tension, continuity and bias, then scaled by the lengths of the time spans on either side
// relative to their mean.
void NiTCBFloatKey::CalculateDVals(NiTCBFloatKey& result, float fValSub1, float fValPlus1, float fPreLen,
                                   float fNextLen)
{
    float fromPrevious = result.GetValue() - fValSub1;
    float toNext = fValPlus1 - result.GetValue();

    float continuityMore = 1.0f + result.GetContinuity();
    float continuityLess = 1.0f - result.GetContinuity();
    float biasMore = 1.0f + result.GetBias();
    float biasLess = 1.0f - result.GetBias();
    float halfTension = 0.5f * (1.0f - result.GetTension());
    float tensionMore = halfTension * continuityMore;
    float tensionLess = halfTension * continuityLess;

    result.m_fDS = (tensionLess * biasMore) * fromPrevious + (tensionMore * biasLess) * toNext;
    result.m_fDD = (tensionMore * biasMore) * fromPrevious + (tensionLess * biasLess) * toNext;

    // scaled for the time spans on either side
    float scale = 2.0f / (fPreLen + fNextLen);
    result.m_fDS *= fPreLen * scale;
    result.m_fDD *= fNextLen * scale;
}
}   // namespace f4m_141c52b40

// @f4 0x142af2210
// `dynamic initializer for 'theNiTCBFloatKeyautoloader''   nitcbfloatkey.cpp:23
namespace f4m_142af2220 {
extern uint32_t NiTCBFloatKeyautoloaderresult;
uint32_t NiTCBFloatKey_RegisterLoader();

void init_theNiTCBFloatKeyautoloader()
{
    NiTCBFloatKeyautoloaderresult = NiTCBFloatKey_RegisterLoader();
}
}   // namespace f4m_142af2220
