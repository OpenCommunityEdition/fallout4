#include "f4_common.h"


// @f4 0x140ca3080
// MenuTopicManager::StopRotation   menutopic.cpp:657
namespace f4m_140ca3090 {
extern "C" {
    extern float DAT_142c54444;
}

struct TargetStruct
{
    uint8_t unk00[0x28];
    float field_28;
};

extern "C" bool MenuTopicManager_StopRotation(TargetStruct* self)
{
    if (self->field_28 == DAT_142c54444)
    {
        return true;
    }
    self->field_28 = -1.0f;
    return false;
}
}   // namespace f4m_140ca3090
