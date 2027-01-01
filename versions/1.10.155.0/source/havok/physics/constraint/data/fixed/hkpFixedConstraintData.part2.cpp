#include "f4_common.h"


// @f4 0x14192b860
// hkpFixedConstraintData::getRuntimeInfo   hkpfixedconstraintdata.cpp:76
namespace f4m_14192b870 {
extern float DAT_142cbf224;

struct Object_14192b870
{
    uint8_t unk00[0xc8];
    float value;              
};

struct Result_14192b870
{
    uint32_t unk00;
    uint32_t unk04;
};

void hkpFixedConstraintData_getRuntimeInfo(Object_14192b870* object, bool flag, Result_14192b870* result)
{
    if (!flag && DAT_142cbf224 == object->value)
    {
        result->unk00 = 0;
        result->unk04 = 0;
        return;
    }

    result->unk04 = 6;
    result->unk00 = 0x30;
}
}   // namespace f4m_14192b870
