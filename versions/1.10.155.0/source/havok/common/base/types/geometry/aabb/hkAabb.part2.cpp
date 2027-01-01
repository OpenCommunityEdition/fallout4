#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141655100
// hkAabb::isValid   hkaabb.cpp:12
namespace f4m_141655110 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

bool hkAabb_isValid(const hkAabb* object)
{
    __m128 lower = _mm_load_ps(&object->m_min.x);
    if ((_mm_movemask_ps(_mm_cmpord_ps(lower, lower)) & 7) == 7)
    {
        __m128 upper = _mm_load_ps(&object->m_max.x);
        if ((_mm_movemask_ps(_mm_cmpord_ps(upper, upper)) & 7) == 7)
        {
            if ((_mm_movemask_ps(_mm_cmple_ps(lower, upper)) & 7) == 7)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_141655110
