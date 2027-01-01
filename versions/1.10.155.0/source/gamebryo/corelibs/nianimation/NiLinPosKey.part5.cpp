#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"

// @f4 0x141c4f640
// NiLinPosKey::InterpolateD2   nilinposkey.cpp:86
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c4f650 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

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
class NiLinPosKey : public NiPosKey
{
protected:
    static void InterpolateD2(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (InterpolateD2 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiLinPosKey::InterpolateD2(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiPoint3*>(result) = NiPoint3::ZERO;
}
}   // namespace f4m_141c4f650
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
