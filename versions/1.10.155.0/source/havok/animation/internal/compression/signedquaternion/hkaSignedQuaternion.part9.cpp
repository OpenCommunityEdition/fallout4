#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <algorithm>
#include <utility>
#include <stdint.h>
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <intrin.h>

// @f4 0x141fbff50
// hkSimdFloat32::getConstant<9>   hkssesimdreal.inl:20
namespace f4m_141fbff60 {
extern const __m128 DAT_1438284e0;  // a constant vector

// Stores the constant vector DAT_1438284e0 into the output and returns it.
__m128* hkSimdFloat32_getConstant(__m128* out)
{
    *out = DAT_1438284e0;
    return out;
}
}   // namespace f4m_141fbff60

// @f4 0x141fbff60
// hkVector4f::getConstant<9>   hkvector4f.inl:528
namespace f4m_141fbff70 {
extern char DAT_1438284e0;

class BGSProcedureRangeExecState
{
public:
    const void* hkVector4f_getConstant() const;
};

const void* BGSProcedureRangeExecState::hkVector4f_getConstant() const
{
    return &DAT_1438284e0;
}
}   // namespace f4m_141fbff70
