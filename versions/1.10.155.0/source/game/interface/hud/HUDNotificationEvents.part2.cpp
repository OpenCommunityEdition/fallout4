#include "f4_common.h"


// @f4 0x140a64340
// ExperienceMeterDisplayData::operator==   hudnotificationevents.cpp:39
namespace f4m_140a64350 {
struct TargetStruct
{
    uint32_t unk00;
    float unk04;
    uint8_t unk08;
    uint8_t unk09;
};

extern "C" bool ExperienceMeterDisplayData_op_equals(TargetStruct* self, TargetStruct* val)
{
    if (self->unk00 == val->unk00)
    {
        if (self->unk04 == val->unk04)
        {
            if (self->unk08 == val->unk08)
            {
                if (self->unk09 != 0)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
}   // namespace f4m_140a64350

// @f4 0x140a64410
// ExperienceModelData::operator==   hudnotificationevents.cpp:68
namespace f4m_140a64420 {
extern "C" bool XPChangeData_op_equals(void* self, void* other);

struct Cls_140a64420 {
    uint8_t unk00[0x10];
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
};

extern "C" bool ExperienceModelData_op_equals(Cls_140a64420* self, Cls_140a64420* other)
{
    if (XPChangeData_op_equals(self, other) &&
        self->f10 == other->f10 &&
        self->f14 == other->f14 &&
        self->f18 == other->f18 &&
        self->f1c == other->f1c &&
        self->f20 == other->f20 &&
        self->f24 == other->f24) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a64420
