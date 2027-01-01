#include "f4_common.h"


// @f4 0x140c7c180
// ReferenceEffect::CheckAge   referenceeffect.cpp:142
namespace f4m_140c7c190 {
// Reasoned: whether forced (0x40) or the value (0x10) is within [0, limit (0x20)).
struct FUN_140c7c190_Object
{
    bool ReferenceEffect_CheckAge() const;

    uint8_t unk00[0x10];
    float   value; // 0x10
    uint8_t unk14[0xc];
    float   limit; // 0x20
    uint8_t unk24[0x1c];
    bool    forced; // 0x40
};

bool FUN_140c7c190_Object::ReferenceEffect_CheckAge() const
{
    return forced || (value >= 0.0f && value < limit);
}
}   // namespace f4m_140c7c190
