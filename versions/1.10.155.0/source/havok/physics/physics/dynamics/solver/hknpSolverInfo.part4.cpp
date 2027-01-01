#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1417647b0
// hknpSolverInfo::hknpSolverInfo   hknpsolverinfo.cpp:18
namespace f4m_1417647c0 {
struct Object_1417647c0 {
    uint8_t unk00[0xb0];
    float unkB0;
    uint8_t unkB4[0x18];
    uint32_t unkCC;
};

extern "C" float DAT_142c4b1a8;
extern "C" float DAT_142c4b1a0;
extern "C" __m128 DAT_142dc03e0;
extern "C" float DAT_142dc44b0;
extern "C" float DAT_142c5442c;
extern "C" float DAT_142c4b7a8;

void hknpSolverInfo_setTauAndDamping(Object_1417647c0* object, float weight, float minimum);
void hknpSolverInfo_setStepInfo(Object_1417647c0* object, const void* config, float scale, float delta, int count, int flags);
void hknpSolverInfo_setMaxTimDistance(Object_1417647c0* object, float threshold);

Object_1417647c0* hknpSolverInfo_ctor(Object_1417647c0* __restrict object)
{
    hknpSolverInfo_setTauAndDamping(object, DAT_142c4b1a0, DAT_142c4b1a8);

    __m128 config = DAT_142dc03e0;
    hknpSolverInfo_setStepInfo(object, &config, DAT_142c5442c, DAT_142dc44b0, 4, 1);

    object->unkB0 = 0.1f;
    hknpSolverInfo_setMaxTimDistance(object, DAT_142c4b7a8);
    object->unkCC = 0;

    return object;
}
}   // namespace f4m_1417647c0

// @f4 0x141764b80
// hknpSolverInfo::setMaxTimDistance   hknpsolverinfo.cpp:31
namespace f4m_141764b90 {
extern float DAT_142c7a5e0;
extern __m128 hkMath_hkSse_floatTwo;

struct SolverInfo
{
    char pad[0x60];
    float invValue[4];
    float refinedValue[4];
};

struct SimdFloat4
{
    __m128 value;
    SimdFloat4() {}
    SimdFloat4(float scalar) { value = _mm_shuffle_ps(_mm_load_ss(&scalar), _mm_load_ss(&scalar), 0); }
    operator __m128() const { return value; }
};

void hknpSolverInfo_setMaxTimDistance(SolverInfo* self, float x)
{
    float inv = DAT_142c7a5e0 / x;
    SimdFloat4 v(inv);
    __m128 r = _mm_rcp_ps(v);
    _mm_store_ps(self->invValue, v);
    __m128 product = _mm_mul_ps(v, r);
    __m128 refined = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    __m128 result = _mm_mul_ps(refined, r);
    _mm_store_ps(self->refinedValue, result);
}
}   // namespace f4m_141764b90
