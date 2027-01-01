#include "f4_common.h"


// @f4 0x140ae5780
// XPChangeData::operator==   xpchangedata.cpp:32
namespace f4m_140ae5790 {
struct TargetStruct
{
    uint32_t unk00;
    float unk04;
    float unk08;
    uint8_t unk0c;
};

extern "C" bool XPChangeData_op_equals(TargetStruct* self, TargetStruct* val)
{
    if (self->unk00 == val->unk00)
    {
        if (self->unk04 == val->unk04)
        {
            if (self->unk08 == val->unk08)
            {
                if (self->unk0c == val->unk0c)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
}   // namespace f4m_140ae5790
