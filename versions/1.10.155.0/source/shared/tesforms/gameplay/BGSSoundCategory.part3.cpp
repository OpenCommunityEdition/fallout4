#include "f4_common.h"


// @f4 0x1404bd8d0
// BGSSoundCategory::SetMinFrequencyMult   bgssoundcategory.cpp:289
namespace f4m_1404bd8e0 {
extern float DAT_142c48d60;
extern float DAT_142c5442c;

struct Object
{
    uint8_t unknown000[0x5c];
    float value;
};

void BGSSoundCategory_SetMinFrequencyMult(Object* object, float value)
{
    if (value > DAT_142c48d60)
    {
        object->value = DAT_142c48d60;
        return;
    }
    if (value < DAT_142c5442c)
    {
        object->value = DAT_142c5442c;
        return;
    }
    object->value = value;
}
}   // namespace f4m_1404bd8e0
