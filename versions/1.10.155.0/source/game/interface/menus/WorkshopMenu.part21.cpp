#include "f4_common.h"
#include <math.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>

// @f4 0x140bff390
// EaseOutInterpolator::operator()   bstinterpolator.h:80
namespace f4m_140bff3a0 {
float EaseOutInterpolator_op_call(uint8_t *self,float a1)
{
    float v1;
    float v2;

    v1 = (float)cosf((3.1415927f - a1 * 3.1415927f) * 0.5f);
    v2 = 1.0f;
    if ((v1 <= 1.0f) && (v2 = 0.0f, 0.0f <= v1)) {
        v2 = v1;
    }
    return v2;
}
}   // namespace f4m_140bff3a0
