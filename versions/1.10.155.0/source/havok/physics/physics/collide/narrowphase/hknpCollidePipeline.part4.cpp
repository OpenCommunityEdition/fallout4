#include "f4_common.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418f2360
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_1418f2370 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1418f2370

// @f4 0x1418f2390
// hkMath::prefetch128   hkssemathfuncs.inl:639
namespace f4m_1418f23a0 {
void hkMath_prefetch128(const void* p)
{
    _mm_prefetch((const char*)p, _MM_HINT_NTA);
}
}   // namespace f4m_1418f23a0

// @f4 0x1418f23a0
// hkMath::min2<int,int>   hkssemathfuncs.inl:856
namespace f4m_1418f23b0 {
int hkMath_min2(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1418f23b0

// @f4 0x1418f3320
// hknpCvxCvxCdDetector_buildJacobians   hknpconvexconvexcollisiondetector.inl:22
namespace f4m_1418f3330 {
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef void (*Callback9V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpCvxCvxCdDetector_buildJacobians_f(int64_t argument1,int64_t argument2,uint64_t *argument3,uint64_t *argument4, int64_t argument5,int argument6,uint64_t argument7,uint64_t argument8)
{
  int64_t *value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int64_t **)(*(int64_t *)(argument1 + 0x30) + 0x568);
  ((Callback6V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument8), (uint64_t)(argument3[2]), (uint64_t)(*argument3), (uint64_t)(argument4[2]), (uint64_t)(*argument4));
  value3 = 0;
  do {
    value2 = *value1;
    argument4[4] = *(uint64_t *)(argument5 + 0x98);
    ((Callback9V)(*(uint64_t *)(value2 + 0x68)))((uint64_t)(value1), (uint64_t)(argument8), (uint64_t)(0), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x18)), (uint64_t)(argument7), (uint64_t)(argument5), (uint64_t)(argument3), (uint64_t)(argument4));
    value3 = value3 + 1;
    argument5 = argument5 + 0x100;
  } while (value3 < argument6);
  return;
}
}   // namespace f4m_1418f3330

// @f4 0x1418f3470
// hkBlockStreamBase::RandomAccessConsumer::~RandomAccessConsumer   hkblockstreambaseiterators.h:366
namespace f4m_1418f3480 {
struct PointerHolder_1418f3480 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* pointer;
};

void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(PointerHolder_1418f3480* holder);

void hkBlockStreamBase_RandomAccessConsumer_dtor(PointerHolder_1418f3480* holder)
{
    if (holder->pointer != 0) {
        hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(holder);
        holder->pointer = 0;
    } else {
        holder->pointer = 0;
    }
}
}   // namespace f4m_1418f3480

// @f4 0x1418f34b0
// hknpJacobianConsumer::~hknpJacobianConsumer
namespace f4m_1418f34c0 {
struct PointerHolder_1418f3480;

struct PointerHolder_1418f34c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* pointer;
};
void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(PointerHolder_1418f3480*);

void hknpJacobianConsumer_dtor(PointerHolder_1418f34c0* holder)
{
    if (holder->pointer != 0) {
        hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock((PointerHolder_1418f3480*)holder);
        holder->pointer = 0;
    } else {
        holder->pointer = 0;
    }
}
}   // namespace f4m_1418f34c0

// @f4 0x1418f3d00
// hknpCollidePipeline_exportActivePair   hknpcollidepipeline.cpp:149
namespace f4m_1418f3d10 {
// src: PC_PDB_2019 0x1418f3d10 (declaration types; members are read and written at byte offsets)

uint8_t* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(uint8_t*);

void hknpCollidePipeline_exportActivePair_f(uint64_t a0, uint64_t a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t t0;
    uint8_t t1;
    uint8_t* r2;
    uint32_t t3;
    t0 = *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x3e);
    t1 = *(uint8_t*)((uint8_t*)(uint8_t*)a1 + 0x3e);
    if (((int32_t)((uint32_t)*(int32_t*)(a2 + 0x10) + 0xc) <= 0xfe0)) {
        v0 = (uint8_t*)((*(uint64_t*)(a2 + 0x8) + (uint64_t)0x20) + (uint64_t)(int64_t)*(int32_t*)(a2 + 0x10));
    } else {
        r2 = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(a2);
        v0 = r2;
    }
    t3 = *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x2c);
    *(uint32_t*)(a2 + 0x10) = (*(uint32_t*)(a2 + 0x10) + 0xc);
    *(uint32_t*)(a2 + 0x14) = (*(uint32_t*)(a2 + 0x14) + 1);
    *(uint8_t*)(v0 + 0x8) = (uint8_t)t0;
    *(uint8_t*)(v0 + 0x9) = (uint8_t)t1;
    ((uint32_t*)(v0))[0] = t3;
    *(uint32_t*)(v0 + 0x4) = *(uint32_t*)((uint8_t*)(uint8_t*)a1 + 0x2c);
}
}   // namespace f4m_1418f3d10
