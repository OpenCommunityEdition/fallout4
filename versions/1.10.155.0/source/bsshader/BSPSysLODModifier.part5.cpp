#include "f4_common.h"


// @f4 0x1428c7dc0
// BSPSysLODModifier::IsEqual   bspsyslodmodifier.cpp:146
namespace f4m_1428c7dd0 {
extern "C" bool NiPSysModifier_IsEqual(void* self, void* other);

struct Cls_1428c7dd0 {
    uint8_t unk00[0x30];
    float field30;
    float field34;
    float field38;
    float field3c;
};

extern "C" bool BSPSysLODModifier_IsEqual(Cls_1428c7dd0* self, Cls_1428c7dd0* other)
{
    if (!NiPSysModifier_IsEqual(self, other)) {
        return false;
    }
    if (other->field30 != self->field30) {
        return false;
    }
    if (other->field34 != self->field34) {
        return false;
    }
    if (other->field38 != self->field38) {
        return false;
    }
    if (other->field3c != self->field3c) {
        return false;
    }
    return true;
}
}   // namespace f4m_1428c7dd0
