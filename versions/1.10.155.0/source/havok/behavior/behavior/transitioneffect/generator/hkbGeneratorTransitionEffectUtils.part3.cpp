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
