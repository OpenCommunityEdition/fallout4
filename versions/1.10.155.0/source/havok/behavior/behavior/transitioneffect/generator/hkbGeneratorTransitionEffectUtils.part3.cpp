#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <windows.h>

// @f4 0x1419bec30
// hkbGeneratorTransitionEffectUtils::getCappedBlendInAndBlendOutDuration   hkbgeneratortransitioneffectutils.cpp:91
namespace f4m_1419bec40 {
struct Layout_1419bec40
{
    char pad00[0xc0];
    float total;      
    float first;      
    float second;     
};

void hkbGeneratorTransitionEffectUtils_getCappedBlendInAndBlendOutDuration(Layout_1419bec40* layout, float* outFirst, float* outSecond)
{
    float first = layout->first;
    float sum = first + layout->second;

    if (sum > layout->total)
    {
        float scaled = layout->total / sum * first;
        *outFirst = scaled;
        *outSecond = layout->total - scaled;
    }
    else
    {
        *outFirst = first;
        *outSecond = layout->second;
    }
}
}   // namespace f4m_1419bec40

// @f4 0x1419bec80
// hkEnum<enum hkbGeneratorTransitionEffect::ChildState,signed char>::operator enum hkbGeneratorTransitionEffect::ChildState   hkbasetypes.h:759
namespace f4m_1419bec90 {
// src: PC_PDB_2019 0x1419bec90  hkEnum<hkbGeneratorTransitionEffect::ChildState,signed char>::operator hkbGeneratorTransitionEffect::ChildState() const
struct hkEnum_operator_enum_hkbGeneratorTransitionEffect_ChildState
{
    int8_t value;             // 0x00
    int get() const;
};

int hkEnum_operator_enum_hkbGeneratorTransitionEffect_ChildState::get() const
{
    return value;
}
}   // namespace f4m_1419bec90
