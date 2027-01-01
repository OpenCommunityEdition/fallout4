#include "f4_common.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"

// @f4 0x141c53770
// NiTCBPosKey::Interpolate   nitcbposkey.cpp:83
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c53780 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiAnimationKey
{
protected:
    float time;         // 0x00
};
class NiPosKey : public NiAnimationKey
{
protected:
    NiPoint3 position;  // 0x04
};
class NiTCBPosKey : public NiPosKey
{
protected:
    float tension;              // 0x10
    float continuity;           // 0x14
    float bias;                 // 0x18
    NiPoint3 unk1c;
    NiPoint3 firstCoefficient;  // 0x28
    NiPoint3 secondCoefficient; // 0x34
    NiPoint3 thirdCoefficient;  // 0x40
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiTCBPosKey::Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* /*endKey*/, void* result)
{
    const NiTCBPosKey& start = *static_cast<const NiTCBPosKey*>(startKey);
    *static_cast<NiPoint3*>(result) = ((start.thirdCoefficient * fraction + start.secondCoefficient) * fraction + start.firstCoefficient) * fraction + start.position;
}
}   // namespace f4m_141c53780
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
