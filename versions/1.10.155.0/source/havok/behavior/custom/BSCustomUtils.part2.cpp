#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>

// @f4 0x142008af0
// BSCustomUtils::CalcTimeDeltaAdjustedGain   bscustomutils.cpp:20
namespace f4m_142008b00 {
// float BSCustomUtils::CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep)
// src: PC_PDB_2019 0x142008b00
inline float Clamp_142008b00(const float& value, const float& low, const float& high)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&low)), _mm_load_ss(&high)));
}

namespace BSCustomUtils {

// src: PC_PDB_2019 0x142008b00
float CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep)
{
    if (aGain == 1.0f)
        return aGain;
    return Clamp_142008b00(aGain * aTimeStep * 30.0f, 0.0f, 1.0f);
}

}
}   // namespace f4m_142008b00

// @f4 0x142008ca0
// BSCustomUtils::ComputePitchOffsetBetweenVectors   bscustomutils.cpp:82
namespace f4m_142008cb0 {
extern "C" float atan2f(float y, float x);
// src: PC_PDB_2019 0x142008cb0
extern "C" float DAT_142c49ddc;
extern "C" float DAT_142c54430;
extern "C" float DAT_142c49dd8;
extern "C" float DAT_142eac494;
struct Vec { float x, y, z; };
float BSCustomUtils_ComputePitchOffsetBetweenVectors(const Vec* self, const Vec* from)
{
    float len2 = from->x * from->x + from->y * from->y;
    __m128 sv = _mm_load_ss(&len2);
    sv = _mm_sqrt_ss(sv);
    float len = _mm_cvtss_f32(sv);
    float a = atan2f(from->z, len);
    float b = atan2f(self->z, len);
    float d = a - b;
    if (d < DAT_142c49ddc) d = DAT_142c54430 + d;
    if (d > DAT_142c49dd8) d += DAT_142eac494;
    return d;
}
}   // namespace f4m_142008cb0
