#include "f4_common.h"


// @f4 0x141f53f70
// hkbRadialSelectorGenerator::computeFractionOfInterval   hkbradialselectorgenerator.cpp:367
namespace f4m_141f53f80 {
extern float DAT_142c4b1f0;
extern float DAT_142c54430;

float hkbRadialSelectorGenerator_computeFractionOfInterval(float value, float start, float end)
{
    if (start == end)
    {
        if (value == start)
            return 0.0f;
        return DAT_142c4b1f0;
    }
    if (start > end)
    {
        end += DAT_142c54430;
        if (value < start)
            value += DAT_142c54430;
    }
    return (value - start) / (end - start);
}
}   // namespace f4m_141f53f80
