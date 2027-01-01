#include "f4_common.h"
#include <intrin.h>

// @f4 0x141dd9c80
// hclConstraintStiffnessModelUtil::setStiffnessModel   hclconstraintstiffnessmodelutil.cpp:58
namespace f4m_141dd9c90 {
struct EffectParams_141dd9c90 {
    uint8_t unk000[0x1cc];
    int mode;              
    float valueA;          
    float valueB;          
};

void hclConstraintStiffnessModelUtil_setStiffnessModel(EffectParams_141dd9c90* params, int mode, float valueA, float valueB)
{
    params->mode = mode;
    if (mode == 1) {
        params->valueA = 1.0f;
        params->valueB = 1.0f;
    } else {
        params->valueA = valueA;
        params->valueB = valueB;
    }
}
}   // namespace f4m_141dd9c90

// @f4 0x141dd9cc0
// hclConstraintStiffnessModelUtil::setStiffnessModel   hclconstraintstiffnessmodelutil.cpp:79
namespace f4m_141dd9cd0 {
struct EffectParams_141dd9c90;

void hclConstraintStiffnessModelUtil_setStiffnessModel(EffectParams_141dd9c90* params, int a, float b, float c);

struct Group_141dd9cd0
{
    char pad00[0x20];
    EffectParams_141dd9c90** items;     // 0x20
    int count;                          // 0x28

    void hclConstraintStiffnessModelUtil_setStiffnessModel_2(int a, float b, float c);
};

void Group_141dd9cd0::hclConstraintStiffnessModelUtil_setStiffnessModel_2(int a, float b, float c)
{
    for (int i = 0; i < count; ++i)
        hclConstraintStiffnessModelUtil_setStiffnessModel(items[i], a, b, c);
}
}   // namespace f4m_141dd9cd0
