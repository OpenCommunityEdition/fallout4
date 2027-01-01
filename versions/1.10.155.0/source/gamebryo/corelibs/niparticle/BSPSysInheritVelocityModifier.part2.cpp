#include "f4_common.h"
#include "NiPoint3.h"
#include <cmath>
#include <math.h>

// @f4 0x141c5c930
// BSPSysInheritVelocityModifier::IsEqual   bspsysinheritvelocitymodifier.cpp:175
namespace f4m_141c5c940 {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSPSysInheritVelocityModifier@@); compared fields from this function
class BSPSysInheritVelocityModifier {
public:
    virtual ~BSPSysInheritVelocityModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiPoint3 value38;   // 38
    NiPoint3 value44;   // 44
    float value50;      // 50
    float value54;      // 54
    float value58;      // 58
    float value5C;      // 5C
};

bool NiPSysModifier_IsEqual(BSPSysInheritVelocityModifier* modifier, BSPSysInheritVelocityModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysInheritVelocityModifier) and RTTI. Equal
// when the modifier base is equal and the two vectors and four factors match.
bool IsEqual(BSPSysInheritVelocityModifier* modifier, BSPSysInheritVelocityModifier* other)
{
    bool equal = NiPSysModifier_IsEqual(modifier, other);
    if (equal) {
        equal &= SamePoint(modifier->value38, other->value38);
        equal &= SamePoint(modifier->value44, other->value44);
        equal &= modifier->value50 == other->value50;
        equal &= modifier->value54 == other->value54;
        equal &= modifier->value58 == other->value58;
        equal &= modifier->value5C == other->value5C;
    }
    return equal;
}
}   // namespace f4m_141c5c940

// @f4 0x142af2480
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2490 {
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
}   // namespace f4m_142af2490

// @f4 0x142af24a0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af24b0 {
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
}   // namespace f4m_142af24b0
