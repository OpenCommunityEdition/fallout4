#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>

// @f4 0x140243aa0
// HK2NI   bhkconvert.h:112
namespace f4m_140243ab0 {
// src: the lane masks the game reads (the x, y and z lane of a four-lane vector); they have no symbol-map name
extern __declspec(align(16)) const float DAT_142c62ef0[4];
extern __declspec(align(16)) const float DAT_142c62f00[4];
extern __declspec(align(16)) const float DAT_142c62f20[4];

struct Vector3_140243ab0
{
    float x;
    float y;
    float z;
};

// src: every lane of the masked value is or'ed into all four lanes
static inline __m128 HorizontalOr_140243ab0(__m128 value)
{
    __m128 shifted = _mm_shuffle_ps(value, value, 0x4e);
    value = _mm_or_ps(shifted, value);
    shifted = _mm_shuffle_ps(value, value, 0xb1);
    return _mm_or_ps(shifted, value);
}

// src: PC_PDB_2019 0x140243ab0 (no symbol-map name: reconstructed from the code)
Vector3_140243ab0* HK2NI_2(Vector3_140243ab0* result, const __m128* value)
{
    // src: the float constant the game loads (69.99125f)
    const __m128 scale = _mm_set_ss(69.99125f);

    __m128 x = _mm_and_ps(_mm_load_ps(DAT_142c62ef0), *value);
    x = HorizontalOr_140243ab0(x);
    x = _mm_mul_ss(x, scale);
    _mm_store_ss(&result->x, x);

    __m128 y = _mm_and_ps(_mm_load_ps(DAT_142c62f00), *value);
    y = HorizontalOr_140243ab0(y);
    y = _mm_mul_ss(y, scale);
    _mm_store_ss(&result->y, y);

    __m128 z = _mm_and_ps(_mm_load_ps(DAT_142c62f20), *value);
    z = HorizontalOr_140243ab0(z);
    z = _mm_mul_ss(z, scale);
    _mm_store_ss(&result->z, z);

    return result;
}
}   // namespace f4m_140243ab0
