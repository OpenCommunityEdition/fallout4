#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <cmath>

// @f4 0x141c7ed30
// BSPSysRecycleBoundModifier::IsEqual   bspsysrecycleboundmodifier.cpp:166
namespace f4m_141c7ed40 {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSPSysRecycleBoundModifier@@); fields from this function, names from the modding community (nif format)
class BSPSysRecycleBoundModifier {
public:
    virtual ~BSPSysRecycleBoundModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiPoint3 boundOffset;   // 30
    NiPoint3 boundExtent;   // 3C
};

bool NiPSysModifier_IsEqual(BSPSysRecycleBoundModifier* modifier, BSPSysRecycleBoundModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysRecycleBoundModifier) and RTTI. Equal when
// the modifier base is equal and the bound offset and extent match.
bool IsEqual(BSPSysRecycleBoundModifier* modifier, BSPSysRecycleBoundModifier* other)
{
    bool equal = NiPSysModifier_IsEqual(modifier, other);
    if (equal) {
        equal &= SamePoint(other->boundOffset, modifier->boundOffset);
        equal &= SamePoint(other->boundExtent, modifier->boundExtent);
    }
    return equal;
}
}   // namespace f4m_141c7ed40

// @f4 0x142af3fa0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af3fb0 {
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
}   // namespace f4m_142af3fb0

// @f4 0x142af3fc0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af3fd0 {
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
}   // namespace f4m_142af3fd0
