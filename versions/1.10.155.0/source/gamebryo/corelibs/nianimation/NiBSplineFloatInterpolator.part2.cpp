#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c38780
// NiBSplineFloatInterpolator::IsEqual   nibsplinefloatinterpolator.cpp:189
namespace f4m_141c38790 {
struct NiBSplineFloatInterpolator { char pad0[0x30]; float m_fValue; int m_nValue; };
bool NiBSplineInterpolator_IsEqual(const NiBSplineFloatInterpolator* a, const NiBSplineFloatInterpolator* b);
bool NiBSplineFloatInterpolator_IsEqual(const NiBSplineFloatInterpolator* self, const NiBSplineFloatInterpolator* other)
{
    if (!NiBSplineInterpolator_IsEqual(self, other))
        return false;
    if (self->m_fValue != other->m_fValue)
        return false;
    return (other->m_nValue == self->m_nValue) ? true : false;
}
}   // namespace f4m_141c38790
