#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <atomic>
#include <new>
#include <utility>
#include "BSScrapArray.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x141d959c0
// hkMath::quadSin   hkssemathfuncs.inl:1199
namespace f4m_141d959d0 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane math routine driven by constant tables.
__m128 hkMath_quadSin(const __m128* input)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, *input);
    __m128 signBit = _mm_and_ps(hkMath_hkSse_signMask, *input);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = hkMath_hkSse_DP1;
    __m128 reduce2 = hkMath_hkSse_DP2;
    __m128 reduce3 = hkMath_hkSse_DP3;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);
    y = _mm_xor_ps(y, signBit);
    return y;
}
}   // namespace f4m_141d959d0

// @f4 0x141d95b10
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_141d95b20 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141d95b20

// @f4 0x141d95c40
// hkMath::sin   hkssemathfuncs.inl:2110
namespace f4m_141d95c50 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadSinInl_141d95c50(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x141d95c50
float sin_141d95c50(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl_141d95c50(rr));
}

}  // namespace hkMath
}   // namespace f4m_141d95c50

// @f4 0x141d95d90
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_141d95da0 {
// hkMath::cos  // src: PDB 1.10.155 (bhkCharacterController.obj)
// Scalar cosine from the Havok SSE math library: reduce the angle to a
// quarter-wave, evaluate the sine and cosine polynomials, pick one and
// clamp the result to 1.0.
extern "C"
{
extern const __m128 hkMath_hkSse_sinCoeff0;   // -1.9515295891e-4
extern const __m128 hkMath_hkSse_sinCoeff1;   //  8.3321608736e-3
extern const __m128 hkMath_hkSse_sinCoeff2;   // -1.6666654611e-1
extern const __m128 hkMath_hkSse_cosCoeff0;   //  2.443315711809948e-5
extern const __m128 hkMath_hkSse_cosCoeff1;   // -1.388731625493765e-3
extern const __m128 hkMath_hkSse_cosCoeff2;   //  4.166664568298827e-2
extern const __m128 hkMath_hkSse_signMask;   // sign mask
extern const __m128 hkMath_hkSse_fourOverPi;   // 4 / pi
extern const __m128 hkMath_hkSse_DP1;   // DP1
extern const __m128 hkMath_hkSse_DP2;   // DP2
extern const __m128 hkMath_hkSse_DP3;   // DP3
extern const __m128 hkMath_hkSse_floatOne;   // 1.0
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5
extern const __m128i hkMath_hkSse_intOne;  // integer one
}

float hkMath_cos(const float r)
{
    __m128 x = _mm_load_ss(&r);

    // absolute value; the cosine is even
    __m128 v1 = _mm_andnot_ps(hkMath_hkSse_signMask, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);

    // scale by 4/pi and keep the nearest even integer quadrant
    __m128i v3 = _mm_add_epi32(_mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, v1)), one);
    v3 = _mm_andnot_si128(one, v3);

    __m128 v4 = _mm_cvtepi32_ps(v3);
    __m128i v5 = _mm_sub_epi32(v3, two);

    // extended precision reduction: x -= y * (DP1 + DP2 + DP3)
    __m128 v6 = _mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, v4), v1);
    v6 = _mm_add_ps(v6, _mm_mul_ps(hkMath_hkSse_DP2, v4));
    v6 = _mm_add_ps(v6, _mm_mul_ps(hkMath_hkSse_DP3, v4));

    // sign toggles for every other quadrant
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(v5, _mm_add_epi32(two, two)), 29);

    // polynomial selection mask
    __m128 polyMask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(v5, two), _mm_setzero_si128()));

    __m128 v8 = _mm_mul_ps(v6, v6);

    // cosine polynomial, 0 <= |x| <= pi/4
    __m128 cosPart = _mm_mul_ps(v8, hkMath_hkSse_cosCoeff0);
    cosPart = _mm_add_ps(cosPart, hkMath_hkSse_cosCoeff1);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_add_ps(cosPart, hkMath_hkSse_cosCoeff2);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_sub_ps(cosPart, _mm_mul_ps(v8, hkMath_hkSse_floatHalf));
    cosPart = _mm_add_ps(cosPart, hkMath_hkSse_floatOne);

    // sine polynomial, pi/4 <= |x| <= pi/2
    __m128 sinPart = _mm_mul_ps(v8, hkMath_hkSse_sinCoeff0);
    sinPart = _mm_add_ps(sinPart, hkMath_hkSse_sinCoeff1);
    sinPart = _mm_mul_ps(sinPart, v8);
    sinPart = _mm_add_ps(sinPart, hkMath_hkSse_sinCoeff2);
    sinPart = _mm_mul_ps(sinPart, v8);
    sinPart = _mm_add_ps(_mm_mul_ps(sinPart, v6), v6);

    __m128 result = _mm_or_ps(_mm_and_ps(polyMask, sinPart), _mm_andnot_ps(polyMask, cosPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    result = _mm_xor_ps(result, _mm_castsi128_ps(sign));
    return _mm_cvtss_f32(result);
}
}   // namespace f4m_141d95da0

// @f4 0x141d95ef0
// bhkCharacterState::update   bhkcharactercontroller.cpp:535
namespace f4m_141d95f00 {
class bhkCharacterState;

// src: RTTI (slot 5 of bhkCharacterState's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharacterState_update(bhkCharacterState* object)
{
}
}   // namespace f4m_141d95f00

// @f4 0x141d95f00
// bhkCharacterState::change   bhkcharactercontroller.cpp:541
namespace f4m_141d95f10 {
class bhkCharacterState;

// src: RTTI (slot 6 of bhkCharacterState's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharacterState_change(bhkCharacterState* object)
{
}
}   // namespace f4m_141d95f10

// @f4 0x141d95f10
// DamageImpactData::DamageImpactData   bhkcharactercontroller.cpp:479
namespace f4m_141d95f20 {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
	float f10;
	float f14;
	float f18;
	char pad1c[0x4];
	float f20;
	float f24;
	float f28;
	char pad2c[0x4];
	unsigned __int64 u30;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* DamageImpactData_ctor(Object* apThis)
{
	apThis->f0 = NiPoint3_ZERO;
	apThis->f4 = DAT_145c08da4;
	apThis->f8 = DAT_145c08da8;
	apThis->f10 = NiPoint3_ZERO;
	apThis->f14 = DAT_145c08da4;
	apThis->f18 = DAT_145c08da8;
	apThis->f20 = NiPoint3_ZERO;
	apThis->f24 = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apThis->u30 = 0;
	apThis->f28 = v0;
	return apThis;
}
}   // namespace f4m_141d95f20

// @f4 0x141d95fa0
// DamageImpactData::DamageImpactData   bhkcharactercontroller.cpp:489
namespace f4m_141d95fb0 {
class bhkNPCollisionObject
{
public:
    void* vftable;
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arOther) : ptr(arOther.ptr)
    {
        T* obj = arOther.ptr;
        if (obj)
            _InterlockedIncrement(&obj->refCount);
        ptr = obj;
    }

    T* ptr;
};

struct __declspec(align(16)) NiPoint3A
{
    NiPoint3A(const NiPoint3A& arOther)
    {
        _mm_store_ps(f, _mm_load_ps(arOther.f));
    }
    union
    {
        __m128 value;
        float f[4];
    };
};

struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;

    DamageImpactData(const DamageImpactData& arSource);
};

// src: PC_PDB_2019 0x141d95fb0
DamageImpactData::DamageImpactData(const DamageImpactData& arSource)
    : kLocation(arSource.kLocation)
    , kNormal(arSource.kNormal)
    , kVelocity(arSource.kVelocity)
    , spColObj(arSource.spColObj)
{
}
}   // namespace f4m_141d95fb0

// @f4 0x141d95fe0
// DamageImpactData::operator=   bhkcharactercontroller.cpp:497
namespace f4m_141d95ff0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141d95ff0_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t DamageImpactData_op_assign(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == arg2)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
        if (!(value211 == value251)) {
            if (!(value251 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value251)->value);
            }
            *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value251;
            if (!(value211 == 0)) {
                const uint32_t atomicValue521 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value211)->value));
                if (!(atomicValue521 != 0)) {
                    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value211);
                    reinterpret_cast<DispatchInterface141d95ff0_3d*>(value211)->Invoke();
                }
            }
        }
        const __m128 value641 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
        _mm_store_ps(reinterpret_cast<float*>(arg1), value641);
        const __m128 value701 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
        _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value701);
        const __m128 value781 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x20));
        _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value781);
    }
    return arg1;
}
}   // namespace f4m_141d95ff0

// @f4 0x141d96050
// hknpBSMoveLimitModifier::getEnabledFunctions   bhkcharactercontroller.cpp:1156
namespace f4m_141d96060 {
class hknpBSMoveLimitModifier {
public:
    virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x141d96060
int hknpBSMoveLimitModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace f4m_141d96060

// @f4 0x141d96060
// hknpBSMoveLimitModifier::manifoldProcessCallback   bhkcharactercontroller.cpp:1171
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141d96070 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hknpBody {
public:
    enum Flags { IS_STATIC = 1, IS_KEYFRAMED = 4, MOVE_LIMIT = 0x08000000 };

    hkTransformf m_transform;
    hkUint32 m_flags;
};

class hknpMotion {
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];

    float getMass() const
    {
        hkVector4f inverse;
        inverse.load<4>(m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
        return mass.getReal();
    }
};

struct hknpCdBody {
    const hknpBody* m_body;
    const class hknpShape* m_shape;
    const hknpMotion* m_motion;
};

struct hknpManifold {
    unsigned char contactData[0xe0];
    hkVector4f m_inverseMassFactors[2];
};

class hknpSimulationThreadContext;
class hknpModifierSharedData;

class hknpBSMoveLimitModifier {
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& threadContext,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& bodyA,
                                         const hknpCdBody& bodyB, hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x141d96070
void hknpBSMoveLimitModifier::manifoldProcessCallback(const hknpSimulationThreadContext&,
                                                     const hknpModifierSharedData&, const hknpCdBody& bodyA,
                                                     const hknpCdBody& bodyB, hknpManifold* __restrict manifold)
{
    const hknpBody* const body1 = bodyA.m_body;
    const bool limitedA = body1 && (body1->m_flags & hknpBody::MOVE_LIMIT);
    const hknpBody* const body2 = bodyB.m_body;
    const bool limitedB = body2 && (body2->m_flags & hknpBody::MOVE_LIMIT);
    if (limitedA == limitedB) {
        return;
    }

    const float minimumMass = 95.0f;
    const unsigned int nonDynamic = hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED;
    if (limitedA && body2 && !(body2->m_flags & nonDynamic) && bodyB.m_motion->getMass() > minimumMass) {
        manifold->m_inverseMassFactors[1].setZero();
    } else if (limitedB && body1 && !(body1->m_flags & nonDynamic) && bodyA.m_motion->getMass() > minimumMass) {
        manifold->m_inverseMassFactors[0].setZero();
    }
}
}   // namespace f4m_141d96070
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141d97b10
// bhkCharacterControllerCinfo::SetManager   bhkcharactercontroller.cpp:640
namespace f4m_141d97b20 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d97b20 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_141d97b20& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object holding an hkRefPtr<T> at +0x38.  src: reasoned
struct HavokReferenceOwner_141d97b20 {
    void SetReference(hkReferencedObject* pointer);

    uint8_t unk000[0x38];
    hkRefPtr_141d97b20 object;
};

// src: reasoned name (replaces the held object)
void HavokReferenceOwner_141d97b20::SetReference(hkReferencedObject* pointer)
{
    object = pointer;
}
}   // namespace f4m_141d97b20

// @f4 0x141d97ba0
// bhkCharacterControllerCinfo::ReleaseDefaultManager   bhkcharactercontroller.cpp:649
namespace f4m_141d97bb0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

class Shared_141d97bb0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

extern Shared_141d97bb0* bhkCharacterControllerCinfo_pDefaultManager;

struct ScopedMemoryContext_141d97bb0
{
    explicit ScopedMemoryContext_141d97bb0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141d97bb0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void bhkCharacterControllerCinfo_ReleaseDefaultManager()
{
    ScopedMemoryContext_141d97bb0 scope(0x35);
    Shared_141d97bb0* r = bhkCharacterControllerCinfo_pDefaultManager;
    if (r)
        r->Release();
}
}   // namespace f4m_141d97bb0

// @f4 0x141d97c30
// bhkCharacterControllerCinfo::ReleaseDefaultShape   bhkcharactercontroller.cpp:1219
namespace f4m_141d97c40 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// A static hkRefPtr (one reference-counted Havok object pointer).
extern hkReferencedObject* bhkCharacterControllerCinfo_spDefaultConvexShape;

// src: reasoned name (drops the static pointer's reference and clears it)
void ReleaseHavokReference_141d97c40()
{
    if (bhkCharacterControllerCinfo_spDefaultConvexShape)
        bhkCharacterControllerCinfo_spDefaultConvexShape->removeReference();
    bhkCharacterControllerCinfo_spDefaultConvexShape = 0;
}
}   // namespace f4m_141d97c40

// @f4 0x141d97c90
// bhkCharacterController::bhkCharacterController   bhkcharactercontroller.cpp:1316
namespace f4m_141d97ca0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();

struct hkVector4f {
  __m128 v;
  hkVector4f() {}
  hkVector4f(float x, float y, float z, float w) : v(_mm_setr_ps(x, y, z, w)) {}
  hkVector4f(const hkVector4f &o) : v(o.v) {}
  hkVector4f &operator=(const hkVector4f &o) {
    v = o.v;
    return *this;
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};

extern __m128 hkMath_hkSse_signMask, hkMath_hkSse_fourOverPi, hkMath_hkSse_intOne, hkMath_hkSse_DP1,
    hkMath_hkSse_DP2, hkMath_hkSse_DP3, hkMath_hkSse_floatHalf, hkMath_hkSse_cosCoeff0, hkMath_hkSse_cosCoeff1,
    hkMath_hkSse_cosCoeff2, hkMath_hkSse_floatOne, hkMath_hkSse_sinCoeff0, hkMath_hkSse_sinCoeff1, hkMath_hkSse_sinCoeff2;
extern hkVector4f DAT_143828470;
extern NiPoint3 NiPoint3_ZERO;
extern float bhkCharacterController_fMaxSlopeDefaultS, DEG_TO_RAD;

static __forceinline __m128 quadCos(const __m128 &inX) {
  __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
  __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);
  __m128i one = *(__m128i *)&hkMath_hkSse_intOne;
  __m128i two = _mm_add_epi32(one, one);
  __m128i four = _mm_add_epi32(two, two);
  __m128i emm2 = _mm_cvttps_epi32(y);
  emm2 = _mm_add_epi32(emm2, one);
  emm2 = _mm_andnot_si128(one, emm2);
  y = _mm_cvtepi32_ps(emm2);
  emm2 = _mm_sub_epi32(emm2, two);
  __m128i emm0 = _mm_andnot_si128(emm2, four);
  emm0 = _mm_slli_epi32(emm0, 29);
  __m128 sign_bit = _mm_castsi128_ps(emm0);
  __m128 xmm1 = hkMath_hkSse_DP1;
  __m128 xmm2 = hkMath_hkSse_DP2;
  __m128 xmm3 = hkMath_hkSse_DP3;
  xmm1 = _mm_mul_ps(y, xmm1);
  xmm2 = _mm_mul_ps(y, xmm2);
  xmm3 = _mm_mul_ps(y, xmm3);
  x = _mm_add_ps(x, xmm1);
  x = _mm_add_ps(x, xmm2);
  x = _mm_add_ps(x, xmm3);
  y = hkMath_hkSse_cosCoeff0;
  __m128 z = _mm_mul_ps(x, x);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
  y = _mm_mul_ps(y, z);
  y = _mm_mul_ps(y, z);
  __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
  y = _mm_sub_ps(y, tmp);
  y = _mm_add_ps(y, hkMath_hkSse_floatOne);
  __m128 y2 = _mm_load_ps((const float *)&hkMath_hkSse_sinCoeff0);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_mul_ps(y2, x);
  y2 = _mm_add_ps(y2, x);
  emm2 = _mm_and_si128(emm2, two);
  emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
  __m128 poly_mask = _mm_castsi128_ps(emm2);
  y2 = _mm_and_ps(poly_mask, y2);
  y = _mm_andnot_ps(poly_mask, y);
  y = _mm_or_ps(y, y2);
  y = _mm_min_ps(y, hkMath_hkSse_floatOne);
  y = _mm_xor_ps(y, sign_bit);
  return y;
}

static __forceinline __m128 quadSin(const __m128 &inX) {
  __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
  __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);
  __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);
  __m128i one = *(__m128i *)&hkMath_hkSse_intOne;
  __m128i two = _mm_add_epi32(one, one);
  __m128i four = _mm_add_epi32(two, two);
  __m128i emm2 = _mm_cvttps_epi32(y);
  emm2 = _mm_add_epi32(emm2, one);
  emm2 = _mm_andnot_si128(one, emm2);
  y = _mm_cvtepi32_ps(emm2);
  __m128i emm0 = _mm_and_si128(emm2, four);
  emm0 = _mm_slli_epi32(emm0, 29);
  __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
  sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);
  __m128 xmm1 = hkMath_hkSse_DP1;
  __m128 xmm2 = hkMath_hkSse_DP2;
  __m128 xmm3 = hkMath_hkSse_DP3;
  xmm1 = _mm_mul_ps(y, xmm1);
  xmm2 = _mm_mul_ps(y, xmm2);
  xmm3 = _mm_mul_ps(y, xmm3);
  x = _mm_add_ps(x, xmm1);
  x = _mm_add_ps(x, xmm2);
  x = _mm_add_ps(x, xmm3);
  y = hkMath_hkSse_cosCoeff0;
  __m128 z = _mm_mul_ps(x, x);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
  y = _mm_mul_ps(y, z);
  y = _mm_mul_ps(y, z);
  __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
  y = _mm_sub_ps(y, tmp);
  y = _mm_add_ps(y, hkMath_hkSse_floatOne);
  __m128 y2 = hkMath_hkSse_sinCoeff0;
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_mul_ps(y2, x);
  y2 = _mm_add_ps(y2, x);
  emm2 = _mm_and_si128(emm2, two);
  emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
  __m128 poly_mask = _mm_castsi128_ps(emm2);
  y2 = _mm_and_ps(poly_mask, y2);
  y = _mm_andnot_ps(poly_mask, y);
  y = _mm_or_ps(y, y2);
  y = _mm_min_ps(y, hkMath_hkSse_floatOne);
  y = _mm_xor_ps(y, sign_bit);
  return y;
}

static __forceinline float hkCos(const float r) {
  __m128 rr = _mm_load_ss(&r);
  return _mm_cvtss_f32(quadCos(rr));
}
static __forceinline float hkSin(const float r) {
  __m128 rr = _mm_load_ss(&r);
  return _mm_cvtss_f32(quadSin(rr));
}

struct FlagsT { unsigned short v; FlagsT() : v(0) {} };
struct SysPtr { void *p; SysPtr() : p(0) {} };
struct BodyId { unsigned v; BodyId() : v(0xFFFFFFFF) {} };
class NiCollisionObject {
public:
  virtual void DestroyNiCollisionObject();
  char base[0x10];

protected:
  NiCollisionObject();
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
  bhkNPCollisionObjectBase()  {}
  virtual void LockMotionImpl();
  FlagsT flags;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
  bhkNPCollisionObject()  {}
  virtual void CreateInstance();
  SysPtr system;
  BodyId systemBodyIdx;
};

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
  bhkNPCollisionObjectUnlinked() {}
  virtual void UnlinkedPlaceholder();
};

struct BSTEventSourceArray {
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
  BSTEventSourceArray() {
    BSTArrayHeapAllocator_ctor(&block);
    BSTArrayBase_ctor(&count);
  }
};

struct BSTEventSourceLock {
  volatile BSSpinLock state;
  BSTEventSourceLock() {
    state.owningThread = 0;
    state.lockCount = 0;
  }
};
template <class T> struct BSTEventSource {
  BSTEventSourceLock lock;
  BSTEventSourceArray sinks, pendingRegisters, pendingUnregisters;
  bool notifying;
  BSTEventSource() : notifying(false) {}
};
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;

class hknpCharacterStateManager;
class hknpCharacterState {
public:
  enum hknpCharacterStateType { kStateOnGround };
};
class hknpCharacterContext {
public:
  hknpCharacterContext(const hknpCharacterStateManager *,
                       hknpCharacterState::hknpCharacterStateType);
  char data[0x60];
};
class BSBound {
public:
  BSBound();
  char data[0x30];
};

struct MemoryContext {
  volatile unsigned category;
};
extern __declspec(thread) MemoryContext etMemContextS;

struct hkStepInfo {
  float startTime, endTime, deltaTime, invDeltaTime;
};

struct hknpCharacterSurfaceInfo {
  bool isSurfaceDynamic;
  unsigned char supportedState;
  float surfaceDistanceExcess;
  hkVector4f surfaceNormal;
  hkVector4f surfaceVelocity;
  hknpCharacterSurfaceInfo(const hkVector4f &up)
      : isSurfaceDynamic(false), supportedState(2), surfaceDistanceExcess(0),
        surfaceNormal(up) {
    surfaceVelocity.v = _mm_setzero_ps();
  }
};

extern char DAT_143715828, DAT_1438533b8;
template <char *Sentinel> struct HashMapStub {
  unsigned long long pad;
  unsigned capacity, freeCount, goodCount, pad2;
  void *sentinel;
  void *pad3;
  void *entries;
  HashMapStub() : freeCount(0), goodCount(0), pad2(0), sentinel(Sentinel), entries(0) {}
};

class bhkCharacterControllerCinfo {
public:
  char pad0[0x28];
  hknpCharacterState::hknpCharacterStateType state;
  char pad1[0x8];
  const hknpCharacterStateManager *stateManager;
  float stepHeight;
  char pad2[0xc];
  float center, height, radius;
  char pad3[4];
  float actorHeight;
  char pad4[0xc];
  hkVector4f rotCenter;
};

class bhkNPCollisionObject;
struct ShapePair {
  void *a, *b;
  ShapePair() : a(0), b(0) {}
};
class bhkICharOrientationController;
class hknpShape;
struct DamageImpactData;

class bhkCharacterController : public bhkNPCollisionObjectUnlinked,
                               public BSTEventSource<bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<bhkCharacterStateChangeEvent> {
public:
  bhkCharacterController(const bhkCharacterControllerCinfo &arInfo);
  virtual void GetKeepDistanceImpl();
  hkVector4f ForwardVec;
  hkStepInfo StepInfo;
  hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter,
      PushDelta, FakeSupportStart, hkUp, hkSupportNorm;
  BSBound CollisionBound, BumperCollisionBound;
  NiPoint3 CachedLinearVelocity, RemainderDeltaWS;
  bhkICharOrientationController *pOrientationCtrl;
  hknpCharacterSurfaceInfo SurfaceInfo;
  hknpCharacterContext Context;
  unsigned iFlags;
  int eWantState;
  float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics,
      fCenter, fWaterHeight, fJumpHeight, fFallStartHeight, fFallTime, fGravity,
      fPitchAngle, fRollAngle, fPitchMult, fScale, fSwimFloatHeight,
      fActorHeight, fSpeedPct;
  unsigned iPushCount;
  int eShapeType, eSizedShapeType;
  ShapePair spShapes;
  float fRadius, fHeight, fDestRadius, fLODDistance;
  int eSize;
  unsigned iPriority;
  int iSupportCount;
  bhkNPCollisionObject *spSupportBody;
  float fBumpedForce;
  bhkNPCollisionObject *spBumpedBody, *spBumpedCharCollisionObject;
  HashMapStub<&DAT_143715828> BumpedBodyIdExpirationM;
  void *pUserData;
  HashMapStub<&DAT_1438533b8> DamageImpacts;
  float fMaxSlope;
  unsigned eSupportMaterial;
  int eSupportLayer;
  float fStepHeight, StepHeightMod, StepHeightModTimer;
  const float fCastDepthC;
  unsigned iNumCollisions, uiStickyCollisionGroup;
  bool bAllSurfacesStopped, bStickyCollisions, bFakeSupport, bCalculatePitch,
      bUseBumper, bHasBumper, bInAirPreMove;
};

// src: PC_PDB_2019 0x141d97ca0
bhkCharacterController::bhkCharacterController(const bhkCharacterControllerCinfo &arInfo)
    : ForwardVec(1.0f, 0.0f, 0.0f, 0.0f), OutVelocity(DAT_143828470),
      InitialVelocity(DAT_143828470), VelocityMod(DAT_143828470),
      Direction(DAT_143828470), RotCenter(arInfo.rotCenter),
      PushDelta(DAT_143828470), FakeSupportStart(DAT_143828470),
      hkUp(0.0f, 0.0f, 1.0f, 0.0f), hkSupportNorm(DAT_143828470),
      CachedLinearVelocity(NiPoint3_ZERO), RemainderDeltaWS(NiPoint3_ZERO),
      pOrientationCtrl(0), SurfaceInfo(hkVector4f(0.0f, 0.0f, 1.0f, 0.0f)), Context(arInfo.stateManager, arInfo.state),
      iFlags(0), eWantState(0), fVelocityTime(0), fRotMod(0), fRotModTime(0),
      fCalculatePitchTimer(0), fAcrobatics(0), fCenter(arInfo.center),
      fWaterHeight(-FLT_MAX), fJumpHeight(0), fFallStartHeight(0),
      fFallTime(0), fGravity(1.0f), fPitchAngle(0), fRollAngle(0),
      fPitchMult(1.0f), fScale(1.0f), fSwimFloatHeight(0),
      fActorHeight(arInfo.actorHeight), fSpeedPct(0), iPushCount(0),
      eShapeType(2), eSizedShapeType(2), fRadius(arInfo.radius),
      fHeight(arInfo.height), fDestRadius(arInfo.radius), fLODDistance(-1.0f),
      eSize(0), iPriority(0), iSupportCount(0), spSupportBody(0),
      fBumpedForce(0), spBumpedBody(0), spBumpedCharCollisionObject(0),
      pUserData(0), fMaxSlope(hkCos(DEG_TO_RAD * bhkCharacterController_fMaxSlopeDefaultS)),
      eSupportMaterial(0), eSupportLayer(0),
      fStepHeight(arInfo.stepHeight), StepHeightMod(0), StepHeightModTimer(0),
      fCastDepthC(fStepHeight / hkSin(fMaxSlope) * fMaxSlope), iNumCollisions(0), uiStickyCollisionGroup(0),
      bAllSurfacesStopped(false), bStickyCollisions(false), bFakeSupport(false),
      bCalculatePitch(true), bUseBumper(false), bHasBumper(false),
      bInAirPreMove(false) {
  StepInfo.deltaTime = 0;
  unsigned previous = etMemContextS.category;
  etMemContextS.category = previous;
}
}   // namespace f4m_141d97ca0

// @f4 0x141d984e0
// bhkCharacterController::InitSDM   bhkcharactercontroller.cpp:3141
namespace f4m_141d984f0 {
extern int DAT_146543e78;
extern unsigned char DAT_142e427b8[];
extern unsigned char bhkCharacterController_uiBumperMaterialIDS[];
extern unsigned char BumperMaterialName_f[];
extern unsigned char DAT_146543ea0[];
extern void* DAT_1459d6df0;
extern void* DAT_146543e80;
extern void* DAT_146543e90;
void* BSCRC32_GenerateCRC(void*, void*, int, int);
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_QString(void*);
void* bhkCharacterControllerShapeManager_ctor(void*);
void* atexit_f(void (*)());
void InitSDM_2_destroy_BumperMaterialName();

void bhkCharacterController_InitSDM()
{
    if ((DAT_146543e78 & 1) == 0)
    {
        DAT_146543e78 = DAT_146543e78 | 1;
        BSFixedString_ctor(BumperMaterialName_f, "CharacterBumper");
        atexit_f(InitSDM_2_destroy_BumperMaterialName);
    }
    void* result3 = BSFixedString_QString(BumperMaterialName_f);
    BSCRC32_GenerateCRC(bhkCharacterController_uiBumperMaterialIDS, result3, 0 + 1, 0);
    if (DAT_146543e80 == 0)
    {
        void* result5 = bhkCharacterControllerShapeManager_ctor(DAT_146543ea0);
        DAT_146543e80 = result5;
    }
    if (DAT_1459d6df0 == 0)
    {
        DAT_146543e90 = DAT_142e427b8;
        DAT_1459d6df0 = &DAT_146543e90;
    }
}
}   // namespace f4m_141d984f0

// @f4 0x141d98590
// bhkCharacterController::KillSDM   bhkcharactercontroller.cpp:3152
namespace f4m_141d985a0 {
extern void* DAT_146543e80;
void bhkCharacterControllerShapeManager_dtor(void*);

void bhkCharacterController_KillSDM()
{
    if (DAT_146543e80 != 0)
    {
        bhkCharacterControllerShapeManager_dtor(DAT_146543e80);
        DAT_146543e80 = 0;
    }
}
}   // namespace f4m_141d985a0

// @f4 0x141d985c0
// bhkCharacterController::SetPosition   bhkcharactercontroller.cpp:3373
namespace f4m_141d985d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
};


void bhkCharacterController_SetPosition(Object* apArg1)
{
    apArg1->vf52();
}
}   // namespace f4m_141d985d0

// @f4 0x141d985d0
// bhkCharacterController::SetPosition   bhkcharactercontroller.cpp:3364
namespace f4m_141d985e0 {
extern float fBS2HkScaleSC_f;

struct hkVector4 {
    __forceinline hkVector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    float x;
    float y;
    float z;
    float w;
};

class CharacterProxy {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void SetLinearVelocity(const hkVector4& velocity, bool activate, bool wake);

    void bhkCharacterController_SetPosition_2(const NiPoint3& velocity);
};

// Sets the character velocity, converting to Havok units.
void CharacterProxy::bhkCharacterController_SetPosition_2(const NiPoint3& velocity) {
    float scale = fBS2HkScaleSC_f;
    hkVector4 scaled(scale * velocity.x, scale * velocity.y, scale * velocity.z, 0.0f);
    bool activate = true;
    SetLinearVelocity(scaled, activate, activate);
}
}   // namespace f4m_141d985e0

// @f4 0x141d98630
// bhkCharacterController::SetPosition   bhkcharactercontroller.cpp:3356
namespace f4m_141d98640 {
extern __m128 vBS2HkScaleSC_f;   // vBS2HkScaleSC
extern __m128 DirectX_g_XMMask3;

class NiPoint3A : public NiPoint3
{
public:
    float w;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class bhkCharacterController
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34(const hkVector4f& arPos, bool abFlag1, bool abFlag2);   // slot 52, +0x1a0 (real name unknown)
    void SetPosition(const NiPoint3A& arPos);
};

// src: PC_PDB_2019 0x141d98640
void bhkCharacterController::SetPosition(const NiPoint3A& arPos)
{
    hkVector4f hkp;
    hkp.m_quad = _mm_and_ps(_mm_mul_ps(*(const __m128*)&arPos, vBS2HkScaleSC_f), DirectX_g_XMMask3);
    Unk34(hkp, true, true);
}
}   // namespace f4m_141d98640

// @f4 0x141d98670
// bhkCharacterController::SetTransform   bhkcharactercontroller.cpp:3379
namespace f4m_141d98680 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
};


void bhkCharacterController_SetTransform(Object* apArg1)
{
    apArg1->vf56();
}
}   // namespace f4m_141d98680

// @f4 0x141d98680
// bhkCharacterController::ClearPreviousStepCachedData   bhkcharactercontroller.cpp:3384
namespace f4m_141d98690 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    uint8_t pad8[0x388];
    Object4* m390; // +0x390
    uint8_t pad398[0x8];
    Object2* m3a0; // +0x3a0
    Object3* m3a8; // +0x3a8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void bhkCharacterController_ClearPreviousStepCachedData(Object* apArg1)
{
    if (apArg1->m3a0 != 0)
    {
        Object2* value = apArg1->m3a0;
        apArg1->m3a0 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m3a8 != 0)
    {
        Object3* value2 = apArg1->m3a8;
        apArg1->m3a8 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m390 != 0)
    {
        Object4* value3 = apArg1->m390;
        apArg1->m390 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->vf54();
}
}   // namespace f4m_141d98690

// @f4 0x141d98c90
// bhkCharacterController::SetWorld   bhkcharactercontroller.cpp:1368
namespace f4m_141d98ca0 {
// src: PC_PDB_2019 0x141d98ca0
// bhkCharacterController::SetWorld (BSHavok/bhkCharacterController.cpp): moves the controller to another world (or out
// of the world). Leaving a world drops it from that world's per-update character list and clears its body's
// properties there; it is registered again in the new world if it was registered before, and a controller taken out
// of every world loses its cached velocity.

class bhkWorld;
class bhkCharacterController;

// src: PC_PDB_2019 (NiPoint3, with its member-wise assignment)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& aPt)
    {
        x = aPt.x;
        y = aPt.y;
        z = aPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int auiSerialAndIndex) : m_serialAndIndex(auiSerialAndIndex) {}

    unsigned int m_serialAndIndex;
};

// src: PC_PDB_2019 (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// src: PC_PDB_2019 (hknpBodyManager)
class hknpBodyManager
{
public:
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    void clearAllPropertiesFromBody(hknpBodyId bodyId)
    {
        m_threadSafetyCheck.acquireWriteAccess();
        m_bodyManager.clearAllPropertiesFromBody(bodyId);
        m_threadSafetyCheck.releaseWriteAccess();
    }

    char m_baseData00[0x10];
    hknpBodyManager m_bodyManager;                 // 10
    char m_data11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;     // 690
};

// src: PC_PDB_2019 (bhkWorld, reduced)
class bhkWorld
{
public:
    bool RegisterCharacterForNextUpdate(bhkCharacterController& arController);
    bool UnregisterCharacterForNextUpdate(bhkCharacterController& arController);

    void* pVtable;                  // 00
    char cNiObjectData08[0x58];
    hknpBSWorld* spWorldNP;         // 60 hkRefPtr<hknpBSWorld>
};

// src: PC_PDB_2019 (bhkICharOrientationController, reduced: virtual slot 12 takes the new world)
class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void SetWorld(bhkWorld* apWorld);
};

// src: PC_PDB_2019 (bhkCharacterController, reduced)
class bhkCharacterController
{
public:
    enum
    {
        kCharacterControllerReference = 1001
    };

    virtual ~bhkCharacterController();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void SetWorldImpl(bhkWorld* apWorld) = 0;    // 63
    virtual bhkWorld* GetWorldImpl() const = 0;          // 64
    virtual hknpBodyId GetBodyIdImpl() const = 0;        // 65

    void SetWorld(bhkWorld* apWorld);
    void SetBSReference(unsigned int auiType, void* apReference);

    char cBaseData08[0x248];
    NiPoint3 CachedLinearVelocity;                       // 250
    NiPoint3 RemainderDeltaWS;                           // 25c
    bhkICharOrientationController* pOrientationCtrl;     // 268
};

void bhkCharacterController::SetWorld(bhkWorld* apWorld)
{
    bool bWasRegistered = false;
    bhkWorld* pOldWorld = GetWorldImpl();
    if (pOldWorld && pOldWorld != apWorld)
    {
        bWasRegistered = pOldWorld->UnregisterCharacterForNextUpdate(*this);
        hknpBSWorld* pWorldNP = pOldWorld->spWorldNP;
        if (pWorldNP)
        {
            hknpBodyId bodyId = GetBodyIdImpl();
            pWorldNP->clearAllPropertiesFromBody(bodyId);
        }
    }
    pOrientationCtrl->SetWorld(apWorld);
    SetWorldImpl(apWorld);
    if (bWasRegistered && GetWorldImpl())
    {
        GetWorldImpl()->RegisterCharacterForNextUpdate(*this);
    }
    else if (!apWorld)
    {
        CachedLinearVelocity = NiPoint3_ZERO;
    }
    SetBSReference(kCharacterControllerReference, this);
}
}   // namespace f4m_141d98ca0

// @f4 0x141d98dd0
// bhkCharacterController::Jump   bhkcharactercontroller.cpp:1654
namespace f4m_141d98de0 {
struct Object;

struct Object
{
	char pad00[0x304];
	unsigned int u304;
	char pad308[0x1c];
	float f324;
};

extern float fBS2HkScaleSC_f;

void bhkCharacterController_Jump(Object* apThis, float afArg1)
{
	float v0 = fBS2HkScaleSC_f;
	apThis->u304 = 1;
	apThis->f324 = v0 * afArg1;
}
}   // namespace f4m_141d98de0

// @f4 0x141d98e00
// bhkCharacterController::SetCollisionGroup   bhkcharactercontroller.cpp:2509
namespace f4m_141d98e10 {
// bhkCharacterController::SetCollisionGroup: moves the controller into another collision group. The group goes into the
// upper 16 bits of the body's collision filter info (the collision layer in the lower 16 bits stays) and into the
// filter info of every material of the shape's material properties (the property the combined shapes carry).

class NiRTTI;
class NiStream;
struct NiCloningProcess;
class NiAVObject;
struct NiUpdateData;
class bhkWorld;
class hknpShape;

// The collision filter info of a Havok body (Havok's hkCollisionFilterInfo): the collision layer in the lower 16 bits,
// free filter bits in the upper 16 bits. Returned through the hidden pointer (it has a destructor), passed by value in
// a register.
class CFilter
{
public:
    CFilter() : m_data(0) {}
    ~CFilter() {}

    hkUint32 m_data;
};

// The Gamebryo and Havok wrapper classes the shared headers do not carry yet. Virtuals are listed in vftable order with
// their slot offset; a slot without a name in the symbol map is unkXXX, and only this unit's target is defined.
class NiCollisionObject : public NiObject
{
public:
    virtual ~NiCollisionObject();                                             // 00
    virtual void SetSceneGraphObject(NiAVObject* sceneGraphObject);           // 140
    virtual void UpdateWorldData(NiUpdateData& updateData) = 0;               // 148
    virtual void unk150();                                                    // 150
    virtual void unk158();                                                    // 158
};

class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
    virtual void unk160() = 0;                                                // 160
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    virtual void unk160();                                                    // 160
    virtual void CreateInstance(bhkWorld& world);                             // 168
    virtual void AddToWorld(bhkWorld& world);                                 // 170
    virtual void RemoveFromWorld();                                           // 178
    virtual bool SetCollisionFilterInfo(CFilter filterInfo);                  // 180

    CFilter GetCollisionFilterInfo() const;
};

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* sceneGraphObject);           // 140
};

// The character controllers' common base (its private virtuals, slots 49 up, are implemented by the leaf controllers
// and are not needed here).
class bhkCharacterController : public bhkNPCollisionObjectUnlinked
{
public:
    hknpShape* GetShape() const;

    void SetCollisionGroup(unsigned int aiGroup);
};

// Havok's container of keyed properties.
class hkRefCountedProperties : public hkReferencedObject
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

// The next-physics shape (virtuals omitted: none is called here).
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;                       // 10
    hkUint8 m_numShapeKeyBits;              // 12
    hkUint8 m_dispatchType;                 // 13
    float unk14;                            // 14
    hkUint64 m_userData;                    // 18
    hkRefCountedProperties* m_properties;   // 20
};

// One entry of a shape's material properties: the collision filter info and the material of one sub-shape.
class hknpBSMaterial : public hkReferencedObject
{
public:
    hkUint32 uiFilterInfo;                  // 10
    hkUint32 uiMaterialCRC;                 // 14
};

class hknpBSMaterialProperties : public hkReferencedObject
{
public:
    hkArray<hknpBSMaterial> m_materials;    // 10
};

// The three 64-bit words of a material behind its vtable pointer: the reference-counted header of hkReferencedObject
// without the vtable, then the two material words.
struct hknpBSMaterialBody
{
    hkInt32 m_refCount;                      // 00
    hkInt32 m_memSize;                       // 04
    hkUint32 uiFilterInfo;                   // 08
    hkUint32 uiMaterialCRC;                  // 0c
};

// src: PC_PDB_2019 0x141d98e10
void bhkCharacterController::SetCollisionGroup(unsigned int aiGroup)
{
    CFilter info = GetCollisionFilterInfo();
    const hkUint32 ifilter = aiGroup << 16;
    info.m_data = (info.m_data & 0xffff) | ifilter;
    SetCollisionFilterInfo(info);

    hknpShape* shape = GetShape();
    hknpBSMaterialProperties* materials = shape && shape->m_properties ?
        static_cast<hknpBSMaterialProperties*>(shape->m_properties->accessProperty(0xf601)) : 0;
    int i = 0;
    if (materials)
    {
        for (; i < materials->m_materials.getSize(); ++i)
        {
            // Q14: the material is addressed through its words (the reference-count word of material i, the filter info
            // 8 bytes behind it), which keeps the data pointer as the base and the byte offset as the index of the store.
            hknpBSMaterialBody& body = *reinterpret_cast<hknpBSMaterialBody*>(
                &reinterpret_cast<hkUint64*>(materials->m_materials.begin())[i * 3 + 1]);
            body.uiFilterInfo = (body.uiFilterInfo & 0xffff) | ifilter;
        }
    }
}
}   // namespace f4m_141d98e10

// @f4 0x141d98ea0
// bhkCharacterController::SetOrientationController   bhkcharactercontroller.cpp:3283
namespace f4m_141d98eb0 {
class Controller_141d98eb0
{
public:
    virtual ~Controller_141d98eb0();   // 0x00
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual bool IsOwned();            // 0x50
};

struct Owner_141d98eb0
{
    char pad000[0x268];
    Controller_141d98eb0* controller;  // 0x268

    void bhkCharacterController_SetOrientationController(Controller_141d98eb0* replacement);
};

// Replaces the controller, deleting the old one when it is owned and not the replacement.
void Owner_141d98eb0::bhkCharacterController_SetOrientationController(Controller_141d98eb0* replacement)
{
    if (controller && controller->IsOwned() && controller != replacement)
        delete controller;
    controller = replacement;
}
}   // namespace f4m_141d98eb0

// @f4 0x141d98f10
// bhkCharacterController::ReleaseCachedCollisionObjects   bhkcharactercontroller.cpp:3453
namespace f4m_141d98f20 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
};

void bhkCharacterController_ClearPreviousStepCachedData();

void bhkCharacterController_ReleaseCachedCollisionObjects(Object* apThis)
{
	bhkCharacterController_ClearPreviousStepCachedData();
	apThis->V76();
}
}   // namespace f4m_141d98f20

// @f4 0x141d98f50
// bhkCharacterController::SetTrueState   bhkcharactercontroller.cpp:3305
namespace f4m_141d98f60 {
struct Pair_141d98f60 {
    uint32_t a;
    uint32_t b;
};

struct Sub_1416a60d0 {
    uint32_t hknpCharacterContext_getState();
};

struct List_140dee980 {
    void BSTEventSource_Notify(Pair_141d98f60* p);
};

struct Obj_141d98f60 {
    char pad0[0xe0];
    List_140dee980 list;
    char pad1[0x2a0 - 0xe0 - sizeof(List_140dee980)];
    Sub_1416a60d0 sub;
    char pad2[0x2c0 - 0x2a0 - sizeof(Sub_1416a60d0)];
    uint32_t cur;
    char pad3[0x304 - 0x2c4];
    volatile uint32_t state;

    void bhkCharacterController_SetTrueState(uint32_t newState);
};

void Obj_141d98f60::bhkCharacterController_SetTrueState(uint32_t newState)
{
    uint32_t old = state;
    state = newState;
    if (newState != 0xb) {
        Pair_141d98f60 p;
        uint32_t r = sub.hknpCharacterContext_getState();
        uint32_t s = state;
        cur = s;
        p.b = s;
        p.a = r;
        list.BSTEventSource_Notify(&p);
        state = 0xb;
    }
    state = old;
}
}   // namespace f4m_141d98f60

// @f4 0x141d98fe0
// bhkCharacterController::SetSize   bhkcharactercontroller.cpp:3091
namespace f4m_141d98ff0 {
struct Object;
class Type1_268;

struct Object
{
	char pad00[0x268];
	Type1_268* p268;
};

class Type1_268
{

public:
	virtual void V0();
	virtual void V1(Object*, float);
};



void bhkCharacterController_SetSize(Object* apThis, float afArg1)
{
	apThis->p268->V1(apThis, afArg1);
}
}   // namespace f4m_141d98ff0

// @f4 0x141d99000
// bhkCharacterController::GetRadius   bhkcharactercontroller.cpp:1546
namespace f4m_141d99010 {
class TargetObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual int32_t GetKind();

    uint8_t unk08[0xc];
    float value;
};

struct TargetHolder
{
    uint8_t unk00[0x360];
    TargetObject* target;
    uint8_t unk368[8];
    float defaultValue;

    float bhkCharacterController_GetRadius();
};

float TargetHolder::bhkCharacterController_GetRadius()
{
    float result = defaultValue;
    if (target && target->GetKind() == 3)
    {
        result = target->value;
    }
    return result;
}
}   // namespace f4m_141d99010

// @f4 0x141d99070
// bhkCharacterController::SetShapeType   bhkcharactercontroller.cpp:1497
namespace f4m_141d99080 {
// Fallout 4 x64: bhkCharacterController_SetShapeType = bhkCharacterController::SetShapeType (94 bytes)
// src: PDB 1.10.155 bhkCharacterController::SetShapeType

// hkVector4f: 4-component vector from hkmath.  src: PDB 1.10.155
struct hkVector4f {
    float x, y, z, w;
};

// SHAPE_TYPES enum of the character controller.  src: PDB 1.10.155
typedef int SHAPE_TYPES;

// hknpShape: physics shape object.  src: PDB 1.10.155
struct hknpShape;

// hkRefPtr<hknpShape>: reference-counted shape pointer.  src: PDB 1.10.155
struct hkRefPtr {
    hknpShape* m_pntr;
};

// The virtual interface of the character controller: only the slots the
// function reaches are named; the rest pad the table.  src: PDB 1.10.155
struct bhkCharacterController_vtbl {
    virtual void Reserved00() {}  // 0x000
    virtual void Reserved01() {}
    virtual void Reserved02() {}
    virtual void Reserved03() {}
    virtual void Reserved04() {}
    virtual void Reserved05() {}
    virtual void Reserved06() {}
    virtual void Reserved07() {}
    virtual void Reserved08() {}
    virtual void Reserved09() {}
    virtual void Reserved10() {}
    virtual void Reserved11() {}
    virtual void Reserved12() {}
    virtual void Reserved13() {}
    virtual void Reserved14() {}
    virtual void Reserved15() {}
    virtual void Reserved16() {}
    virtual void Reserved17() {}
    virtual void Reserved18() {}
    virtual void Reserved19() {}
    virtual void Reserved20() {}
    virtual void Reserved21() {}
    virtual void Reserved22() {}
    virtual void Reserved23() {}
    virtual void Reserved24() {}
    virtual void Reserved25() {}
    virtual void Reserved26() {}
    virtual void Reserved27() {}
    virtual void Reserved28() {}
    virtual void Reserved29() {}
    virtual void Reserved30() {}
    virtual void Reserved31() {}
    virtual void Reserved32() {}
    virtual void Reserved33() {}
    virtual void Reserved34() {}
    virtual void Reserved35() {}
    virtual void Reserved36() {}
    virtual void Reserved37() {}
    virtual void Reserved38() {}
    virtual void Reserved39() {}
    virtual void Reserved40() {}
    virtual void Reserved41() {}
    virtual void Reserved42() {}
    virtual void Reserved43() {}
    virtual void Reserved44() {}
    virtual void Reserved45() {}
    virtual void Reserved46() {}
    virtual void Reserved47() {}
    virtual void Reserved48() {}
    virtual void Reserved49() {}
    virtual void Reserved50() {}
    virtual void GetPositionImpl(hkVector4f* apOut, bool abExtra) {}  // 0x198 (slot 51)
    virtual void Reserved52() {}
    virtual void Reserved53() {}
    virtual void Reserved54() {}
    virtual void Reserved55() {}
    virtual void Reserved56() {}
    virtual void Reserved57() {}
    virtual void Reserved58() {}
    virtual void Reserved59() {}
    virtual void Reserved60() {}
    virtual void Reserved61() {}
    virtual void Reserved62() {}
    virtual void Reserved63() {}
    virtual void Reserved64() {}
    virtual void Reserved65() {}
    virtual void Reserved66() {}
    virtual void SetShapeImpl(hknpShape* apShape, hkVector4f* apPos) {}  // 0x218 (slot 67)
};

// bhkCharacterController key members from PDB 1.10.155
struct bhkCharacterController : bhkCharacterController_vtbl {
    char pad_0x0[0x34c];                // padding from vtable end (8) to eShapeType (0x354)
    unsigned int eShapeType;            // 0x354
    unsigned int eSizedShapeType;       // 0x358
    hkRefPtr spShapes[2];               // 0x360
    // GetShape is a non-virtual member reached directly
    hknpShape* GetShape();
};

// bhkCharacterController::GetShape  (0x14082c130)
__int64 bhkCharacterController_GetShape(__int64);

// bhkCharacterController::SetShapeType  // src: PDB 1.10.155
void bhkCharacterController_SetShapeType(bhkCharacterController* controller, SHAPE_TYPES aeType)
{
    if (controller->eShapeType != aeType && aeType < 2 && controller->spShapes[aeType].m_pntr != nullptr) {
        controller->eShapeType = aeType;

        hkVector4f hkpos;
        controller->GetPositionImpl(&hkpos, false);

        hknpShape* shape = (hknpShape*)bhkCharacterController_GetShape((__int64)controller);
        controller->SetShapeImpl(shape, &hkpos);
    }
}
}   // namespace f4m_141d99080

// @f4 0x141d99380
// bhkCharacterController::SetNiObject   bhkcharactercontroller.cpp:2533
namespace f4m_141d99390 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
};


void bhkCharacterController_SetNiObject(Object* apArg1)
{
    apArg1->vf40();
}
}   // namespace f4m_141d99390

// @f4 0x141d99390
// bhkCharacterController::IsRBController   bhkcharactercontroller.cpp:3411
namespace f4m_141d993a0 {
struct FUN_141d993a0_Object;

typedef void (*FUN_141d993a0_Method208)(FUN_141d993a0_Object* self, uint32_t* out);
typedef void* (*FUN_141d993a0_Method210)(FUN_141d993a0_Object* self);

struct FUN_141d993a0_VTable {
    uint8_t unk000[0x208];
    FUN_141d993a0_Method208 method208;
    FUN_141d993a0_Method210 method210;
};

struct FUN_141d993a0_Object {
    FUN_141d993a0_VTable* vtable;
};

extern "C" bool bhkCharacterController_IsRBController(FUN_141d993a0_Object* self)
{
    uint32_t value;
    self->vtable->method208(self, &value);
    if (value != 0x7FFFFFFF) {
        void* result = self->vtable->method210(self);
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x72) == 0x10) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141d993a0

// @f4 0x141d99700
// bhkCharacterController::GetBSReference   bhkcharactercontroller.cpp:3297
namespace f4m_141d99710 {
struct Info_141d99710
{
	char pad00[0x60];
	void* handle;               // 0x60
};

struct Result_141d99710
{
	void* data;
};

void* bhkCharacterController_FindBSReference(uint32_t id, void* handle, Result_141d99710* result) throw();

class Object_141d99710
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void v58();
	virtual void v59();
	virtual void v60();
	virtual void v61();
	virtual void v62();
	virtual void v63();
	virtual Info_141d99710* GetInfo();
	virtual void GetResult(Result_141d99710* result);

	void* bhkCharacterController_GetBSReference(uint32_t id);
};

void* Object_141d99710::bhkCharacterController_GetBSReference(uint32_t id)
{
	void* handle = GetInfo() ? GetInfo()->handle : 0;
	Result_141d99710 result;
	GetResult(&result);
	if (handle)
		return bhkCharacterController_FindBSReference(id, handle, &result);
	return 0;
}
}   // namespace f4m_141d99710

// @f4 0x141d99800
// bhkCharacterController::DisableLODDistanceCheck   bhkcharactercontroller.cpp:2453
namespace f4m_141d99810 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt37CToBF800000(uint32_t* fields) {
    fields[223] = 0xbf800000;
}
}   // namespace f4m_141d99810

// @f4 0x141d9a520
// bhkCharacterController::MoveImmobile   bhkcharactercontroller.cpp:1766
namespace f4m_141d9a530 {
extern const hkVector4f DAT_143828470;
extern float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;

struct NiPoint3A {
    float x, y, z, alignment;
};
struct MoveData {
    NiPoint3A Angle, Displacement;
    float fTime, fCurrMoveSpeed;
    bool bVisible, bDeferMove, ForceAllowZTranslation;
};
enum MOVE_RESULTS { NoMovement };
class hknpCharacterState {
public:
    enum hknpCharacterStateType { InAir = 2 };
};
class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

struct ControllerEventSourceStorage { unsigned char storage[88]; };
struct ControllerBoundStorage { unsigned char storage[48]; };
struct CharacterSurfaceStorage { unsigned char storage[48]; };
struct hkStepInfo { float m_startTime, m_endTime, m_deltaTime, m_invDeltaTime; };
struct ControllerPoint3 { float x, y, z; };

class bhkCharacterController {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void SetLinearVelocity(const hkVector4f& velocity);
    MOVE_RESULTS Move(MoveData& arData);
    void ClearHurtfulHits();
    MOVE_RESULTS MoveImmobile(MoveData& arData, bool abAllowFalling);

    unsigned char collisionObjectState[40];
    ControllerEventSourceStorage moveFinishEvents, nonSupportContactEvents, stateChangeEvents;
    hkVector4f ForwardVec;
    hkStepInfo StepInfo;
    hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter;
    hkVector4f PushDelta, FakeSupportStart, hkUp, hkSupportNorm;
    ControllerBoundStorage CollisionBound, BumperCollisionBound;
    ControllerPoint3 CachedLinearVelocity, RemainderDeltaWS;
    void* pOrientationCtrl;
    CharacterSurfaceStorage SurfaceInfo;
    hknpCharacterContext Context;
};

// src: PC_PDB_2019 0x141d9a530
MOVE_RESULTS bhkCharacterController::MoveImmobile(MoveData& arData, bool abAllowFalling)
{
    MOVE_RESULTS result = NoMovement;
    if (abAllowFalling && Context.getState() == hknpCharacterState::InAir) {
        arData.Displacement.x = NiPoint3_ZERO;
        arData.Displacement.y = DAT_145c08da4;
        arData.Displacement.z = DAT_145c08da8;
        result = Move(arData);
    } else {
        SetLinearVelocity(DAT_143828470);
        ClearHurtfulHits();
    }
    return result;
}
}   // namespace f4m_141d9a530

// @f4 0x141d9a5d0
// bhkCharacterController::EnableStepHeightMod   bhkcharactercontroller.cpp:3444
namespace f4m_141d9a5e0 {
struct Object_141d9a5e0
{
    char pad[0x428];
    float a;    // 0x428
    float b;    // 0x42c
};

extern const float DAT_143853350;

void bhkCharacterController_EnableStepHeightMod(Object_141d9a5e0* self)
{
    self->a = DAT_143853350;
    self->b = 4.0f;
}
}   // namespace f4m_141d9a5e0

// @f4 0x141d9a600
// bhkCharacterController::Reset   bhkcharactercontroller.cpp:3079
namespace f4m_141d9a610 {
struct Listener_141d9a610 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Reset();
};

// Clears bit 2 of the flags at +0x300 and the vector at +0x1E0, then resets the listener at +0x268.
void bhkCharacterController_Reset(char* object)
{
    *reinterpret_cast<uint32_t*>(object + 0x300) &= ~4u;
    *reinterpret_cast<__m128*>(object + 0x1E0) = _mm_setzero_ps();
    (*reinterpret_cast<Listener_141d9a610**>(object + 0x268))->Reset();
}
}   // namespace f4m_141d9a610

// @f4 0x141d9a630
// bhkCharacterController::UpdateState   bhkcharactercontroller.cpp:1664
namespace f4m_141d9a640 {
extern "C" uint32_t hknpCharacterContext_getState(void* self);
extern "C" void BSTEventSource_Notify(void* self, void* arg);

struct Cls_141d9a640 {
    uint8_t unk00[0xe0];
    uint8_t field0e0[0x1e0];
    uint32_t field2c0;
    uint8_t unk2c4[0x40];
    uint32_t field304;
};

extern "C" void bhkCharacterController_UpdateState(Cls_141d9a640* self)
{
    if (self->field304 == 0xb) {
        return;
    }
    uint32_t v = hknpCharacterContext_getState(&self->field0e0[0x1c0]);
    uint32_t edx = self->field304;
    self->field2c0 = edx;
    struct {
        uint32_t a;
        uint32_t b;
    } arg;
    arg.a = v;
    arg.b = edx;
    BSTEventSource_Notify(&self->unk00[0xe0], &arg);
    self->field304 = 0xb;
}
}   // namespace f4m_141d9a640

// @f4 0x141d9a690
// bhkCharacterController::UpdateFalling   bhkcharactercontroller.cpp:1683
namespace f4m_141d9a6a0 {
// Partial layout of the character controller, enough for the fall timer.
struct bhkCharacterController
{
    uint8_t pad_000[0x158];
    float fDeltaTime; // hkStepInfo::m_deltaTime
    uint8_t pad_15C[0x32C - 0x15C];
    float fFallTime;

    void UpdateFalling(); // src: PDB 1.10.155
};

void bhkCharacterController::UpdateFalling() // src: PDB 1.10.155
{
    fFallTime = fDeltaTime + fFallTime;
}
}   // namespace f4m_141d9a6a0

// @f4 0x141d9a6b0
// bhkCharacterController::SetVelocityModifier   bhkcharactercontroller.cpp:1693
namespace f4m_141d9a6c0 {
struct FUN_141d9a6c0_Object {
    char unknown0[0x180];
    __m128 velocity;
    char unknown190[0x178];
    float time;
};

extern float DAT_142c48d60;
extern __m128 vBS2HkScaleSC_f;
extern __m128 DirectX_g_XMMask3;

static inline __m128 SumOfSquares(__m128 v)
{
    __m128 sq = _mm_mul_ps(v, v);
    __m128 x = _mm_shuffle_ps(sq, sq, 0);
    __m128 y = _mm_shuffle_ps(sq, sq, 0x55);
    __m128 z = _mm_shuffle_ps(sq, sq, 0xaa);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// Replaces the stored vector with the scaled, masked input when the input is longer and the time is positive.
void bhkCharacterController_SetVelocityModifier(FUN_141d9a6c0_Object* object, const __m128* input, float time)
{
    if (time > 0.0f) {
        __m128 scale = _mm_set1_ps(DAT_142c48d60 / time);
        __m128 v = _mm_and_ps(_mm_mul_ps(*input, vBS2HkScaleSC_f), DirectX_g_XMMask3);
        v = _mm_mul_ps(v, scale);
        if (_mm_ucomigt_ss(SumOfSquares(v), SumOfSquares(object->velocity))) {
            object->time = time;
            object->velocity = v;
        }
    }
}
}   // namespace f4m_141d9a6c0

// @f4 0x141d9a740
// bhkCharacterController::ApplyVelocityMod   bhkcharactercontroller.cpp:1746
namespace f4m_141d9a750 {
struct FUN_141d9a750_Struct
{
    uint8_t unk000[0x160];
    __m128 unk160;
    uint8_t unk170[0x10];
    __m128 unk180;
    uint8_t unk190[0x170];
    uint32_t unk300;
    uint8_t unk304[0x4];
    float unk308;
};

extern "C" void bhkCharacterController_ApplyVelocityMod(FUN_141d9a750_Struct* self)
{
    float value = self->unk308;
    __m128 zero = _mm_setzero_ps();
    if (value > 0.0f) {
        if ((self->unk300 & 0x1800) != 0) {
            return;
        }
        __m128 scale = _mm_set1_ps(value);
        __m128 result = _mm_add_ps(_mm_mul_ps(scale, self->unk180), self->unk160);
        self->unk160 = result;
        return;
    }
    self->unk180 = zero;
}
}   // namespace f4m_141d9a750

// @f4 0x141d9a840
// bhkCharacterController::SetSupportBody   bhkcharactercontroller.cpp:2459
namespace f4m_141d9a850 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x390.  src: reasoned name
struct Holder {
    char unknown000[0x390];
    RefObject* object;

    void bhkCharacterController_SetSupportBody(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::bhkCharacterController_SetSupportBody(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141d9a850

// @f4 0x141d9a880
// bhkCharacterController::GetSupportBody   bhkcharactercontroller.cpp:2465
namespace f4m_141d9a890 {
struct Obj {
    char m_pad_0x0[0x390];
    void* m_value;
};

void* bhkCharacterController_GetSupportBody(Obj* self) { return self->m_value; }
}   // namespace f4m_141d9a890

// @f4 0x141d9a890
// bhkCharacterController::SetBumpedBody   bhkcharactercontroller.cpp:2471
namespace f4m_141d9a8a0 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x3a0.  src: reasoned name
struct Holder {
    char unknown000[0x3a0];
    RefObject* object;

    void bhkCharacterController_SetBumpedBody(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::bhkCharacterController_SetBumpedBody(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141d9a8a0

// @f4 0x141d9a8d0
// bhkCharacterController::GetBumpedBody   bhkcharactercontroller.cpp:2477
namespace f4m_141d9a8e0 {
struct Obj {
    char m_pad_0x0[0x3a0];
    void* m_value;
};

void* bhkCharacterController_GetBumpedBody(Obj* self) { return self->m_value; }
}   // namespace f4m_141d9a8e0

// @f4 0x141d9a8e0
// bhkCharacterController::SetBumpedCharacterController   bhkcharactercontroller.cpp:2483
namespace f4m_141d9a8f0 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x3a8.  src: reasoned name
struct Holder {
    char unknown000[0x3a8];
    RefObject* object;

    void bhkCharacterController_SetBumpedCharacterController(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::bhkCharacterController_SetBumpedCharacterController(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141d9a8f0

// @f4 0x141d9a920
// bhkCharacterController::GetBumpedCharacterController   bhkcharactercontroller.cpp:2488
namespace f4m_141d9a930 {
struct Obj {
    char m_pad_0x0[0x3a8];
    void* m_value;
};

void* bhkCharacterController_GetBumpedCharacterController(Obj* self) { return self->m_value; }
}   // namespace f4m_141d9a930

// @f4 0x141d9b5b0
// bhkCharacterController::ClearHurtfulHits   bhkcharactercontroller.cpp:2421
namespace f4m_141d9b5c0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern uint32_t DAT_1438cce00;

extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct ScopedMemoryContext_141d9b5c0
{
    explicit ScopedMemoryContext_141d9b5c0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141d9b5c0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    int refCount;   // 0x08
};

struct DamageImpactData
{
    char pad00[0x30];
    NiRefObject* spBody;    // 0x30
};

struct DamageImpactEntry
{
    void* key;                  // 0x00
    DamageImpactData* value;    // 0x08
    DamageImpactEntry* next;    // 0x10
};

struct DamageImpactMap
{
    char pad00[0xc];
    uint32_t capacity;          // 0x0c
    uint32_t freeCount;         // 0x10
    uint32_t freeIdx;           // 0x14
    char pad18[0x10];
    DamageImpactEntry* entries; // 0x28
};

class bhkCharacterController
{
public:
    void ClearHurtfulHits() throw();

    char pad00[0x3e8];
    DamageImpactMap DamageImpacts;
};

// src: PC_PDB_2019 0x141d9b5c0
void bhkCharacterController::ClearHurtfulHits() throw()
{
    ScopedMemoryContext_141d9b5c0 scope(0x35);
    DamageImpactMap& map = DamageImpacts;
    if (map.entries)
    {
        uint32_t n = map.capacity;
        if (n)
        {
            DamageImpactEntry* e = map.entries;
            do
            {
                n--;
                if (e->next)
                {
                    DamageImpactData* d = e->value;
                    if (d)
                    {
                        NiRefObject* body = d->spBody;
                        if (body && AtomicDecrement((long*)&body->refCount) == 0)
                            body->DeleteThis();
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        DAT_1438cc980.Deallocate(d, true);
                    }
                    e->next = 0;
                }
                e++;
            } while (n);
        }
    }
    else
        map.capacity = 0;
    map.freeCount = map.capacity;
    map.freeIdx = map.capacity;
}
}   // namespace f4m_141d9b5c0

// @f4 0x141d9b6b0
// bhkCharacterController::SetNoSim   bhkcharactercontroller.cpp:3291
namespace f4m_141d9b6c0 {
struct Listener_141d9b6c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Changed();
};

// Sets or clears flag 0x20000 of the object's flags (+0x300) and tells its listener (+0x268).
void bhkCharacterController_SetNoSim(char* object, bool enable)
{
    if (enable) {
        *reinterpret_cast<uint32_t*>(object + 0x300) |= 0x20000;
        (*reinterpret_cast<Listener_141d9b6c0**>(object + 0x268))->Changed();
    } else {
        *reinterpret_cast<uint32_t*>(object + 0x300) &= ~0x20000u;
        (*reinterpret_cast<Listener_141d9b6c0**>(object + 0x268))->Changed();
    }
}
}   // namespace f4m_141d9b6c0

// @f4 0x141d9b6f0
// bhkCharacterController::FindBSReference   bhkcharactercontroller.cpp:1224
namespace f4m_141d9b700 {
// Havok 2014.1 types, as far as this function needs them.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hkBitFieldStorage
{
    hkArray<hkUint32> m_words;
    int m_numBits;
};

struct hkBitField
{
    hkBitFieldStorage m_storage;

    __forceinline int getSize() const { return m_storage.m_numBits; }
    __forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }
};

class hknpBodyManager
{
public:
    // One property's values for all bodies, with a bit per body that has one.
    struct PropertyBuffer
    {
        int m_propertySize;
        int m_capacity;
        hkBitField m_occupancy;
        void** m_properties;
    };

    char pad[0x58];
    hkMapBase<hkUint16, PropertyBuffer*> m_propertyMap; // 0x58, by property key

    // The address of a body's value for a property, or null when the body has none.
    __forceinline void* const* getProperty(hknpBodyId id, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
            return 0;
        if ((unsigned int)buffer->m_occupancy.getSize() <= id.value() || !buffer->m_occupancy.get(id.value()))
            return 0;
        return &buffer->m_properties[id.value()];
    }
};

class hknpBSWorld
{
public:
    hknpBodyManager m_bodyManager; // 0x000
    char pad[0x690 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

    const hknpBodyManager& getBodyManager() const { return m_bodyManager; }

    __forceinline void* const* getBodyProperty(hknpBodyId id, unsigned short key) const
    {
        const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck).acquireReadAccess();
        void* const* p = getBodyManager().getProperty(id, key);
        const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck).releaseReadAccess();
        return p;
    }
};

class bhkCharacterController
{
public:
    static void* FindBSReference(unsigned int aiKey, const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
};

// The game object stored on a physics body under a property key, or null.
// src: PC_PDB_2019 0x141d9b700
void* bhkCharacterController::FindBSReference(unsigned int aiKey, const hknpBSWorld* apWorld, const hknpBodyId& arBodyId)
{
    const hknpBodyId id = arBodyId;
    if (id.isValid())
    {
        void* const* pProperty = apWorld->getBodyProperty(id, (unsigned short)aiKey);
        if (pProperty)
            return *pProperty;
    }
    return 0;
}
}   // namespace f4m_141d9b700

// @f4 0x141d9b7b0
// bhkCharacterController::IsHurtfulBody   bhkcharactercontroller.cpp:1244
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141d9b7c0 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo

extern float bhkCharacterController_fMinHurtfulMass; // Minimum mass for a dynamic body to hurt a character.

class hknpBody {
public:
    enum Flags { IS_STATIC = 1, IS_DYNAMIC = 2, IS_KEYFRAMED = 4 };
    char transform[0x40];
    unsigned int flags;
    unsigned int collisionFilterInfo;
};

class hknpMotion {
public:
    char centerOfMassAndOrientation[0x20];
    hkHalf inverseInertiaAndMass[4];

    float getMass() const
    {
        hkVector4f inverse;
        inverse.load<4>(inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
        return mass.getReal();
    }
};

class bhkCharacterController {
public:
    static bool IsHurtfulBody(const hknpBody& body, const hknpMotion& motion);
};

// src: PC_PDB_2019 0x141d9b7c0
bool bhkCharacterController::IsHurtfulBody(const hknpBody& body, const hknpMotion& motion)
{
    enum { LayerMask = 0x7F, ProjectileLayer = 6 };
    return (body.flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC)) &&
           (((body.flags & hknpBody::IS_DYNAMIC) && !(body.flags & hknpBody::IS_KEYFRAMED) &&
             motion.getMass() >= bhkCharacterController_fMinHurtfulMass) ||
            (body.collisionFilterInfo & LayerMask) == ProjectileLayer);
}
}   // namespace f4m_141d9b7c0
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141d9b820
// bhkCharacterController::CheckLayerForGoodPos   bhkcharactercontroller.cpp:2958
namespace f4m_141d9b830 {
// Tells whether a kind (1 to 39) is enabled by a set of four switches; kinds outside that range are always enabled.

// Four on/off switches.
struct Unknown141d9b830Flags {
    bool unk0;
    bool unk1;
    bool unk2;
    bool unk3;
};

bool bhkCharacterController_CheckLayerForGoodPos(int kind, const Unknown141d9b830Flags* flags)
{
    bool enabled = true;
    switch (kind) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
    case 11:
    case 15:
    case 18:
    case 19:
    case 20:
    case 21:
    case 25:
    case 29:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
        enabled = false;
        break;
    case 12:
    case 14:
    case 16:
    case 22:
    case 23:
    case 24:
        enabled = flags->unk0;
        break;
    case 8:
    case 30:
    case 32:
    case 33:
        enabled = flags->unk1;
        break;
    case 17:
        enabled = flags->unk2;
        break;
    case 1:
    case 2:
    case 3:
    case 9:
    case 13:
    case 26:
    case 27:
    case 28:
    case 31:
        enabled = flags->unk3;
        break;
    }
    return enabled;
}
}   // namespace f4m_141d9b830

// @f4 0x141d9c680
// bhkCharacterController::GetCharController   bhkcharactercontroller.cpp:3073
namespace f4m_141d9c690 {
void bhkCharacterController_FindBSReference(int, void*, void*);

void bhkCharacterController_GetCharController(void* apArg1, void* apArg2)
{
    bhkCharacterController_FindBSReference(0x3e9, apArg1, apArg2);
}
}   // namespace f4m_141d9c690

// @f4 0x141d9c6a0
// bhkCharacterController::HoldCollisionObjectResources   bhkcharactercontroller.cpp:3396
namespace f4m_141d9c6b0 {
uint64_t BSTArray_Add(uint64_t, uint64_t);

void bhkCharacterController_HoldCollisionObjectResources(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1 + 0x390);
        if (!(value281 == 0)) {
            BSTArray_Add(arg2, arg1 + 0x390);
        }
        const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
        if (!(value491 == 0)) {
            BSTArray_Add(arg2, arg1 + 0x3a0);
        }
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a8);
        if (!(value701 == 0)) {
            BSTArray_Add(arg2, arg1 + 0x3a8);
        }
    }
}
}   // namespace f4m_141d9c6b0

// @f4 0x141d9c710
// bhkCharacterController::Init   bhkcharactercontroller.cpp:1339
namespace f4m_141d9c720 {
class NiAVObject;
class bhkICharOrientationController;

// Character setup description filled in by the caller.  // src: PDB 1.10.155
struct bhkCharacterControllerCinfo
{
    void** vftable;                 // 0x000
    NiAVObject* pObject;            // 0x008
    void* iColFilter;               // 0x010
    void* pWorld;                   // 0x018
    float fAcrobatics;              // 0x020
    float fGravity;                 // 0x024
    int eStartState;                // 0x028
    char unk02c[0x04];
    void* spNiShape;                // 0x030
    void* spManager;                // 0x038
    float fStepHeight;              // 0x040
    float fScale;                   // 0x044
    int eShapeType;                 // 0x048
    unsigned int iPriority;         // 0x04C
    float fCenter;                  // 0x050
    float fHeight;                  // 0x054
    float fRadius;                  // 0x058
    float fDestRadius;              // 0x05C
    float fActorHeight;             // 0x060
    unsigned int uiFlags;           // 0x064
    char unk068[0x08];
    char RotCenter[0x10];           // 0x070
    void* spShapes[2];              // 0x080
    char unk090[0x03];
    bool bHasBumper;                // 0x093
};

// The parts of the character controller this function touches.  // src: PDB 1.10.155
class bhkCharacterController
{
public:
    void** vftable;                                 // 0x000
    char unk008[0x268 - 0x008];
    bhkICharOrientationController* pOrientationCtrl;  // 0x268
    char unk270[0x300 - 0x270];
    unsigned int iFlags;                            // 0x300
    int eWantState;                                 // 0x304
    char unk308[0x318 - 0x308];
    float fAcrobatics;                              // 0x318
    char unk31c[0x330 - 0x31c];
    float fGravity;                                 // 0x330
    char unk334[0x384 - 0x334];
    unsigned int iPriority;                         // 0x384
    char unk388[0x441 - 0x388];
    bool bHasBumper;                                // 0x441

protected:
    void Init(bhkCharacterControllerCinfo const& arInfo);  // src: PC_PDB_2019 0x141d9c720
};

// Per-thread memory-context id, saved and restored around the setup.  // src: reasoned
extern __declspec(thread) int etMemContextS;

// Head of the engine memory context handed to the allocator, and its init fence.
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// Shared biped orientation controller used when the info asks for no new one.
extern bhkICharOrientationController* DAT_1465434b0;

void bhkCharacterController_InitShapes(bhkCharacterController*, bhkCharacterControllerCinfo const&);      // InitShapes
void MemoryManager_UpdateInitState(void*, unsigned int*);                                            // UpdateInitState
void* MemoryManager_Allocate(void*, unsigned int, unsigned int, bool);                        // Allocate
void* bhkQuadOrientationController_ctor(void*, bhkCharacterController*, NiAVObject*);                     // quad orientation controller ctor

typedef void (*InitPhysicsSystemImplFn)(bhkCharacterController*, bhkCharacterControllerCinfo const&);

// Saves the thread's memory-context id on construction.  // src: reasoned
struct ContextMarker
{
    int saved;

    ContextMarker()
        : saved(etMemContextS)
    {
        etMemContextS = 0x38;
    }
};

void bhkCharacterController::Init(bhkCharacterControllerCinfo const& arInfo)
{
    ContextMarker marker;

    if ( ((unsigned char)(arInfo.uiFlags >> 25) & 1) != 0 )
        iFlags |= 0x02000000;
    else
        iFlags &= ~0x02000000;

    if ( ((unsigned char)(arInfo.uiFlags >> 26) & 1) != 0 )
        iFlags |= 0x04000000;
    else
        iFlags &= ~0x04000000;

    if ( (arInfo.uiFlags & 1) != 0 )
        iFlags |= 1;
    else
        iFlags &= ~1;

    if ( ((unsigned char)(arInfo.uiFlags >> 19) & 1) != 0 )
        iFlags |= 0x00080000;
    else
        iFlags &= ~0x00080000;

    if ( ((unsigned char)(arInfo.uiFlags >> 30) & 1) != 0 )
        iFlags |= 0x40000000;
    else
        iFlags &= ~0x40000000;

    eWantState = arInfo.eStartState;
    fAcrobatics = arInfo.fAcrobatics;
    fGravity = arInfo.fGravity;
    iPriority = arInfo.iPriority;
    bHasBumper = arInfo.bHasBumper;

    bhkCharacterController_InitShapes(this, arInfo);
    ((InitPhysicsSystemImplFn)vftable[0x190 / 8])(this, arInfo);

    if ( (arInfo.uiFlags & 1) != 0 )
    {
        if ( DAT_1438cce00 != 2 )
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        bhkICharOrientationController* ctrl =
            (bhkICharOrientationController*)MemoryManager_Allocate(DAT_1438cc980, 0xE0, 0x10, true);
        if ( ctrl )
            ctrl = (bhkICharOrientationController*)bhkQuadOrientationController_ctor(ctrl, this, arInfo.pObject);

        pOrientationCtrl = ctrl;
    }
    else
    {
        pOrientationCtrl = DAT_1465434b0;
    }

    etMemContextS = marker.saved;
}
}   // namespace f4m_141d9c720

// @f4 0x141d9cd40
// bhkCharacterController::SetSupportMaterial   bhkcharactercontroller.cpp:2182
namespace f4m_141d9cd50 {
struct WorldLock
{
    void hknpThreadSafetyCheck_acquireReadAccess();
    void hknpThreadSafetyCheck_releaseReadAccess();
};

struct BodyEntry
{
    uint8_t unk00[0x44];
    uint32_t filterInfo;
    void* shape;
    uint8_t unk50[0x40];
};

struct PhysicsWorld
{
    uint8_t unk000[0x20];
    BodyEntry* bodies;
    uint8_t unk028[0x668];
    WorldLock lock;

    BodyEntry* GetBody(int32_t index)
    {
        lock.hknpThreadSafetyCheck_acquireReadAccess();
        BodyEntry* body = &bodies[index];
        lock.hknpThreadSafetyCheck_releaseReadAccess();
        return body;
    }
};

struct WorldHolder
{
    uint8_t unk00[0x60];
    PhysicsWorld* world;
};

namespace hknpCharacterProxy { struct Contact
{
    uint8_t unk00[0x28];
    int32_t bodyIndex;
    uint32_t shapeKey;
}; }

uint32_t bhkUtilFunctions_GetMaterialForShape(void* shape, uint32_t shapeKey);
bool bhkUtilFunctions_GetMaterialIsStairs(uint32_t material);

class bhkCharacterController
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual WorldHolder* GetWorldHolder();

protected:
    void SetSupportMaterial(const hknpCharacterProxy::Contact& point);
public:

    uint8_t unk008[0x2f8];
    uint32_t flags;
    uint8_t unk304[0x118];
    uint32_t material;
    uint32_t layer;
};

// Caches the material and layer of the body hit at the contact point, once. // src: PC_PDB_2019 0x141d9cd50
void bhkCharacterController::SetSupportMaterial(const hknpCharacterProxy::Contact& point)
{
    if (material == 0 && point.bodyIndex != 0x7fffffff)
    {
        PhysicsWorld* world = (*GetWorldHolder()).world;
        int32_t index = point.bodyIndex;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        world->lock.hknpThreadSafetyCheck_acquireReadAccess();
        BodyEntry* body = &world->bodies[index];
        world->lock.hknpThreadSafetyCheck_releaseReadAccess();
        layer = body->filterInfo & 0x7f;
        material = bhkUtilFunctions_GetMaterialForShape(body->shape, point.shapeKey);
        if (bhkUtilFunctions_GetMaterialIsStairs(material))
            flags |= 0x1000000;
        else
            flags &= ~0x1000000;
    }
}
}   // namespace f4m_141d9cd50

// @f4 0x141d9dcc0
// bhkCharacterController::IsShapeConsideredPenetrating   bhkcharactercontroller.cpp:2547
namespace f4m_141d9dcd0 {
// src: PC_PDB_2019 0x141d9dcd0 (symbol map: bhkCharacterController::IsShapeConsideredPenetrating,
//      bhkUtilFunctions::GetMaterialForShape and GetMaterialIsStairs)

class hknpBSWorld;
class hknpShape;

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int shapeKey);
    bool GetMaterialIsStairs(unsigned int material);
}

class bhkCharacterController
{
protected:
    static bool IsShapeConsideredPenetrating(const hknpBSWorld* world, const hknpShape* shape, bool penetrating,
                                             bool alwaysPenetrating, unsigned int shapeKey);
};

bool bhkCharacterController::IsShapeConsideredPenetrating(const hknpBSWorld* world, const hknpShape* shape,
                                                          bool penetrating, bool alwaysPenetrating,
                                                          unsigned int shapeKey)
{
    bool result;
    if (!penetrating && alwaysPenetrating)
    {
        result = true;
    }
    else
    {
        result = penetrating;
        if (result && shape && world)
        {
            result = !bhkUtilFunctions::GetMaterialIsStairs(bhkUtilFunctions::GetMaterialForShape(shape, shapeKey));
        }
    }
    return result;
}
}   // namespace f4m_141d9dcd0

// @f4 0x141d9dd20
// bhkCharacterController::CheckLayerPenetration   bhkcharactercontroller.cpp:2875
namespace f4m_141d9dd30 {
bool bhkCharacterController_CheckLayerPenetration(int type)
{
    if (type == 4 || type == 5 || type == 6 || type == 7 ||
        type == 10 || type == 11 || type == 12 ||
        type == 16 || type == 17 ||
        type == 22 || type == 23 || type == 24 || type == 29)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_141d9dd30

// @f4 0x141d9dd90
// `anonymous namespace'::notImplementedClosestPoints   hknpcollisionquerydispatcher.inl:151
namespace f4m_141d9dda0 {
// Does nothing (an empty override or callback).
void notImplementedClosestPoints_f()
{
}
}   // namespace f4m_141d9dda0

// @f4 0x141d9dda0
// `anonymous namespace'::nopClosestPoints   hknpcollisionquerydispatcher.inl:162
namespace f4m_141d9ddb0 {
// Does nothing (an empty override or callback).
void nopClosestPoints_f()
{
}
}   // namespace f4m_141d9ddb0

// @f4 0x141d9ddb0
// `anonymous namespace'::notImplementedShapeCast   hknpcollisionquerydispatcher.inl:173
namespace f4m_141d9ddc0 {
// Does nothing (an empty override or callback).
void notImplementedShapeCast_f()
{
}
}   // namespace f4m_141d9ddc0

// @f4 0x141d9ddc0
// `anonymous namespace'::nopShapeCast   hknpcollisionquerydispatcher.inl:184
namespace f4m_141d9ddd0 {
// Does nothing (an empty override or callback).
void nopShapeCast_f()
{
}
}   // namespace f4m_141d9ddd0

// @f4 0x141d9ddd0
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_141d9dde0 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_141d9dde0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x141d9dde0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_141d9dde0
}   // namespace f4m_141d9dde0

// @f4 0x141d9e830
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_141d9e840 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_141d9e840
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_141d9e840
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_141d9e840
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_141d9e840* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_141d9e840
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_141d9e840
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_141d9e840
{
    Context_141d9e840(const Context_141d9e840& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_141d9e840 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_141d9e840
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_141d9e840
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_141d9e840* shape,
                         unsigned int key, ChildShape_141d9e840* child, void** queryData);
};

struct Walker_141d9e840
{
    void* dispatcher;                       // 0x00
    ChildListener_141d9e840* listener;      // 0x08
    ChildShape_141d9e840* childShape;       // 0x10
};

struct ChildData_141d9e840
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_141d9e840
{
    ChildData_141d9e840 lower;
    ChildData_141d9e840 upper;
};

void hknpTriangleShape_setVertices(ChildShape_141d9e840* child, ChildData_141d9e840* data, ChildData_141d9e840* out0,
                   ChildData_141d9e840* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_141d9e840* walker, Query_141d9e840* query, Context_141d9e840* context,
                   const Filter_141d9e840* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_141d9e840* walker, const Query_141d9e840* query, const Context_141d9e840* context,
                   const Filter_141d9e840* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_141d9e840* shape = (Shape_141d9e840*)query->shape;
    ChildCollection_141d9e840* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_141d9e840 data;
        children->GetChild(i, &data);
        ChildShape_141d9e840* child = walker->childShape;
        ChildBounds_141d9e840 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_141d9e840 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_141d9e840 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_141d9e840

// @f4 0x141d9ea70
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_141d9ea80 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_141d9ea80

// @f4 0x141d9edb0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_141d9edc0 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_141d9edc0

// @f4 0x141d9f9f0
// bhkICharOrientationController::~bhkICharOrientationController   bhkcharactercontroller.cpp:514
namespace f4m_141d9fa00 {
// src: RTTI
class bhkICharOrientationController
{
public:
    bhkICharOrientationController() {}
    virtual ~bhkICharOrientationController();

    void bhkICharOrientationController_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void bhkICharOrientationController::bhkICharOrientationController_dtor()
{
    this->bhkICharOrientationController::bhkICharOrientationController();
}
}   // namespace f4m_141d9fa00

// @f4 0x141d9fa10
// bhkICharOrientationController::UpdateSupportedImpl   bhkcharactercontroller.cpp:518
namespace f4m_141d9fa20 {
class bhkICharOrientationController;

// src: RTTI (slot 11 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkICharOrientationController_UpdateSupportedImpl(bhkICharOrientationController* object)
{
}
}   // namespace f4m_141d9fa20

// @f4 0x141d9fa20
// bhkICharOrientationController::SetWorldImpl   bhkcharactercontroller.cpp:522
namespace f4m_141d9fa30 {
class bhkICharOrientationController;

// src: RTTI (slot 12 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkICharOrientationController_SetWorldImpl(bhkICharOrientationController* object)
{
}
}   // namespace f4m_141d9fa30

// @f4 0x141d9fa30
// bhkICharOrientationController::UpdateNoSimImpl   bhkcharactercontroller.cpp:525
namespace f4m_141d9fa40 {
class bhkICharOrientationController;

// src: RTTI (slot 13 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkICharOrientationController_UpdateNoSimImpl(bhkICharOrientationController* object)
{
}
}   // namespace f4m_141d9fa40

// @f4 0x141d9fa40
// bhkICharOrientationController::EnableNoSimImpl   bhkcharactercontroller.cpp:529
namespace f4m_141d9fa50 {
class bhkICharOrientationController;

// src: RTTI (slot 14 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkICharOrientationController_EnableNoSimImpl(bhkICharOrientationController* object)
{
}
}   // namespace f4m_141d9fa50

// @f4 0x141d9fa50
// `anonymous namespace'::GetCharacterBumperLayer   bhkcharactercontroller.cpp:456
namespace f4m_141d9fa60 {
struct Object;

struct Object
{
    int m0; // +0x0
};

extern int echarBumperLayer;
extern void* DAT_1458e0ad8;
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_dtor(void*);
unsigned char bhkCollisionFilter_FindLayerByName(void*, void*, void*);

bool GetCharacterBumperLayer_f(Object* apArg1)
{
    int tmp;
    void* value;
    void* result;
    unsigned char result2;
    void* result3;
    if (echarBumperLayer == 0)
    {
        value = DAT_1458e0ad8;
        result = BSFixedString_ctor(&tmp, "L_CHARBUMPER");
        result2 = bhkCollisionFilter_FindLayerByName(value, result, &echarBumperLayer);
        result3 = BSFixedString_dtor(&tmp);
        if (result2 == 0)
        {
            goto L_73;
        }
        apArg1->m0 = echarBumperLayer;
        return (echarBumperLayer != 0);
    }
    apArg1->m0 = echarBumperLayer;
    L_73: ;
    return (echarBumperLayer != 0);
}
}   // namespace f4m_141d9fa60

// @f4 0x141da0640
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::Add<bhkNPCollisionObject *>   bstarray.inl:629
namespace f4m_141da0650 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_2(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_141da0650

// @f4 0x141da06b0
// BSCRC32::CRC<bhkNPCollisionObject *>   bscrc32.h:107
namespace f4m_141da06c0 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141da06c0

// @f4 0x141da06d0
// BSCRC32::CRC<bhkNPCollisionObject *>   bscrc32.h:96
namespace f4m_141da06e0 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_141da06e0

// @f4 0x141da07a0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:342
namespace f4m_141da07b0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141da07b0

// @f4 0x141da0860
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:962
namespace f4m_141da0870 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141da0870

// @f4 0x141da0920
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:962
namespace f4m_141da0930 {
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_141da0930(void* p, bool aligned) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, p, aligned);
}

struct RefObj_141da0930 {
    virtual ~RefObj_141da0930();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ImpactData_141da0930 {
    uint8_t unk00[0x30];
    RefObj_141da0930* obj;
};

struct ScatterEntry_141da0930 {
    void* key;
    ImpactData_141da0930* value;
    ScatterEntry_141da0930* next;
};

struct Deleter_141da0930 {};

struct ScatterTableBase_141da0930 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141da0930* sentinel;
    uint64_t unk18;
    ScatterEntry_141da0930* entries;

    void KillTable(Deleter_141da0930& fn, bool freeMem);
};

// src: PC_PDB_2019 0x141da0930
void ScatterTableBase_141da0930::KillTable(Deleter_141da0930& fn, bool freeMem) {
    ScatterEntry_141da0930* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                ImpactData_141da0930* d = cur->value;
                if (d) {
                    RefObj_141da0930* o = d->obj;
                    if (o) {
                        long c = _InterlockedDecrement(&o->refCount);
                        if (c == 0) {
                            o->DeleteThis();
                        }
                    }
                    BSFree_141da0930(d, true);
                }
                cur->next = 0;
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_141da0930(entries, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_141da0930

// @f4 0x141da0a30
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:438
namespace f4m_141da0a40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141da0a40

// @f4 0x141da0ba0
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:1058
namespace f4m_141da0bb0 {
// Owner of the concurrent lookup table.  src: reasoned name — the routine reads a
// table pointer at +0x20 and waits on the owner between lookup attempts.
struct LookupOwner {
    uint8_t pad0[0x20];
    void* table;
};

// Compute a 32-bit hash of the key into out.  src: modding community.
void BSCRC32_GenerateCRC_2(uint32_t* out, void* key, int flags);

// Try one lookup attempt with the given hash; returns true when it succeeds.
// src: reasoned name (callee of BSTScatterTableBase_SetAtImpl).
bool BSTScatterTableKernel_SetAt(void* owner, void* table, uint32_t hash, void* key, uint64_t arg3, uint64_t arg4);

// Wait for the table to become available for another attempt.  src: reasoned name.
void BSTScatterTableBase_Rehash(void* owner);

// Repeatedly try the table lookup for a key, waiting between attempts until it succeeds.
// src: reasoned name (BSTScatterTableBase_SetAtImpl; no RTTI or string binds this address, Q9).
void BSTScatterTableBase_SetAtImpl(LookupOwner* self, void** key, uint64_t arg3, uint64_t arg4)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    uint32_t bucketHash = hash;
    while (!BSTScatterTableKernel_SetAt(self, self->table, bucketHash, key, arg3, arg4))
        BSTScatterTableBase_Rehash(self);
}
}   // namespace f4m_141da0bb0

// @f4 0x141da0c30
// BSVisit::TraverseScenegraphNPCollision<`anonymous namespace'::FindCharacterWorldObjFunctor>   bsnodevisitation.h:284
namespace f4m_141da0c40 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FindCharacterWorldObjFunctor_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FindCharacterWorldObjFunctor_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141da0c40

// @f4 0x141da0df0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_141da0e00 {
struct hkVector4_141da0e00
{
    __m128 m_quad;
};

struct hkTransform_141da0e00
{
    hkVector4_141da0e00 m_col0;
    hkVector4_141da0e00 m_col1;
    hkVector4_141da0e00 m_col2;
    hkVector4_141da0e00 m_translation;
};

struct QueryFilterData_141da0e00
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_141da0e00 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_141da0e00 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_141da0e00 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_141da0e00* queryFilterData, void* targetShape, hkTransform_141da0e00* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_141da0e00* targetFilterData, void* queryInfo, const hkTransform_141da0e00* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_141da0e00 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_141da0e00

// @f4 0x141da0f70
// hknpBodyManager::getProperty<void *>   hknpbodymanager.inl:276
namespace f4m_141da0f80 {
struct hknpBodyId
{
    uint32_t value;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        void* pad00;                // 0x00
        uint32_t* bitWords;         // 0x08
        char pad10[8];
        uint32_t numBits;           // 0x18
        uint32_t pad1c;
        void* data;                 // 0x20
    };

    template <class T>
    T* getProperty(hknpBodyId bodyId, unsigned short key) const;

    char pad00[0x48];
    char propertyMap[0x10];         // 0x48
};

template <class K>
struct hkMapOperations
{
};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    V getWithDefault(K key, V def) const;
};

// src: PC_PDB_2019 0x141da0f80
template <class T>
T* hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const
{
    typedef hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > Map;
    PropertyBuffer* buffer = ((const Map*)propertyMap)->getWithDefault(key, 0);
    uint32_t id = bodyId.value;
    if (buffer && buffer->numBits > id)
    {
        if ((buffer->bitWords[(int)id >> 5] >> (id & 31)) & 1)
            return (T*)buffer->data + id;
    }
    return 0;
}

template void** hknpBodyManager::getProperty<void*>(hknpBodyId, unsigned short) const;
}   // namespace f4m_141da0f80

// @f4 0x141da0fe0
// hknpWorld::setBodyProperty<void *>   hknpworld.inl:431
namespace f4m_141da0ff0 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpBodyManager_setProperty(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063fbd0() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World_14063fbd0::hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    hknpBodyManager_setProperty(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_141da0ff0

// @f4 0x141da1050
// hknpBodyManager::setProperty<void *>   hknpbodymanager.inl:244
namespace f4m_141da1060 {
// src: PC_PDB_2019 0x141da1060
// Stores a pointer property for one body, creating or growing the property's buffer first when needed.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

template <typename T>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBitField
{
public:
    void set(int index) { m_storage.m_words[index >> 5] |= (1 << (index & 0x1f)); }

    struct Storage
    {
        hkArray<uint32_t> m_words;
    };
    Storage m_storage;
};

struct hknpBodyId
{
    uint32_t value() const { return m_serialAndIndex; }

    uint32_t m_serialAndIndex;
};

template <typename KEY>
struct hkMapOperations
{
};

template <typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

struct hknpBody
{
    uint8_t data[0x90];
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* source);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        uint32_t m_numBodies;
        uint32_t pad1c;
        void* m_properties;
    };

    template <typename T>
    void setProperty(hknpBodyId bodyId, unsigned short key, const T& value);

    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    uint8_t unk20[0x48 - 0x20];
    hkMapBase<unsigned short, PropertyBuffer*> m_propertyMap;
};

template <>
void hknpBodyManager::setProperty<void*>(hknpBodyId bodyId, unsigned short key, void* const& value)
{
    PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
    if (!buffer)
    {
        buffer = PropertyBuffer::construct(sizeof(void*), m_bodies.getCapacity(), 0);
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buffer);
    }
    else if (bodyId.value() >= buffer->m_numBodies)
    {
        PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(void*), m_bodies.getCapacity(), buffer);
        PropertyBuffer::destruct(buffer);
        buffer = newBuffer;
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buffer);
    }
    buffer->m_occupancy.set(bodyId.value());
    ((void**)buffer->m_properties)[bodyId.value()] = value;
}
}   // namespace f4m_141da1060

// @f4 0x141da1130
// BSScrapArray<hknpBody const *>::BSScrapArray<hknpBody const *>   bsscraparray.inl:35
namespace f4m_141da1140 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSScrapArray_ctor(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141da1140

// @f4 0x141da11a0
// BSScrapArray<NiPointer<bhkNPCollisionObject> >::BSScrapArray<NiPointer<bhkNPCollisionObject> >   bsscraparray.inl:23
namespace f4m_141da11b0 {
struct InitializedOwner141da11b0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141da11b0* BSScrapArray_ctor_2(InitializedOwner141da11b0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141da11b0

// @f4 0x141da11d0
// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141da11e0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da11e0

// @f4 0x141da11f0
// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141da1200 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da1200

// @f4 0x141da1210
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141da1220 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da1220

// @f4 0x141da1230
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::BSTArray<hknpBody const *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141da1240 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSTArray_ctor_4(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141da1240

// @f4 0x141da12a0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141da12b0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_5(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141da12b0

// @f4 0x141da12f0
// BSTEventSource<bhkCharacterMoveFinishEvent>::BSTEventSource<bhkCharacterMoveFinishEvent>   bstevent.h:126
namespace f4m_141da1300 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141DA1300 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141DA1300();
};

// Starts unlocked with empty lists.
LockedLists141DA1300::LockedLists141DA1300() : flag(false)
{
}
}   // namespace f4m_141da1300

// @f4 0x141da1360
// BSTEventSource<bhkCharacterStateChangeEvent>::BSTEventSource<bhkCharacterStateChangeEvent>   bstevent.h:126
namespace f4m_141da1370 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
};

struct ArraySize
{
    uint32_t count;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(ArraySize* size);

struct Array
{
    ArrayStorage storage;
    ArraySize size;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

struct UnlockedLockState {};

struct SpinLock
{
    volatile uint32_t owner;
    volatile uint32_t depth;

    SpinLock& operator=(const UnlockedLockState&)
    {
        owner = 0;
        depth = 0;
        return *this;
    }
};

struct WorkLists
{
    SpinLock lock;
    Array pending;
    Array current;
    Array completed;
    bool active;

    WorkLists* BSTEventSource_ctor();
};

WorkLists* WorkLists::BSTEventSource_ctor()
{
    UnlockedLockState unlocked;
    lock = unlocked;
    pending.Array::Array();
    current.Array::Array();
    completed.Array::Array();
    active = false;
    return this;
}
}   // namespace f4m_141da1370

// @f4 0x141da13d0
// BSTEventSource<bhkNonSupportContactEvent>::BSTEventSource<bhkNonSupportContactEvent>   bstevent.h:126
namespace f4m_141da13e0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141DA13E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141DA13E0();
};

// Starts unlocked with empty lists.
LockedLists141DA13E0::LockedLists141DA13E0() : flag(false)
{
}
}   // namespace f4m_141da13e0

// @f4 0x141da1680
// `anonymous namespace'::FindCharacterWorldObjFunctor::FindCharacterWorldObjFunctor   bhkcharactercontroller.cpp:669
namespace f4m_141da1690 {
// Initializes a BSTArrayBase's element count.  src: shared header note
extern "C" void* BSTArrayBase_ctor(void* base);

// Sets the array's size through its allocator functor.  src: reasoned name
extern "C" bool BSTArrayBase_SetAllocSize(void* base, const BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t capacity, uint32_t count, uint32_t alignment);

// A scrap-array allocator whose block bookkeeping is shared with other threads: the scrap heap, the block,
// the capacity, the array base and two trailing link fields.  src: reasoned name
class BSScrapArrayAllocator {
public:
    void* heap;                  // 0x00
    void* data;                  // 0x08
    volatile uint32_t capacity;  // 0x10
    uint32_t pad14;              // 0x14
    BSTArrayBase base;           // 0x18
    volatile void* field20;      // 0x20
    volatile uint16_t field28;   // 0x28
};

// Builds the empty scrap array and reserves its initial storage.  src: reasoned name
void* ScrapArray_Init(BSScrapArrayAllocator* self)
{
    self->heap = NULL;
    self->data = NULL;
    self->capacity = 0;

    BSTArrayBase_ctor(&self->base);

    self->field20 = NULL;
    self->field28 = 0;

    BSTArrayBase_SetAllocSize(&self->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(self),
                  self->capacity, 15, 8);

    return self;
}
}   // namespace f4m_141da1690

// @f4 0x141da1700
// bhkCharacterControllerShapeManager::bhkCharacterControllerShapeManager   bhkcharactercontroller.cpp:64
namespace f4m_141da1710 {
extern unsigned __int64 DAT_146543e80;

struct ReadWriteLock;
extern "C" ReadWriteLock* BSReadWriteLock_ctor(ReadWriteLock* pLock);  // BSReadWriteLock::BSReadWriteLock
extern "C" void hkString_memSet(void* pDest, int value, unsigned int count); // hkString::memSet

struct ConvexKey
{
    float values[9];
};

struct CapsuleKey
{
    float values[7];
};

struct ShapeRef
{
    void* m_pntr;
};

#pragma pack(push, 4)
struct ReadWriteLock
{
    union
    {
        struct
        {
            unsigned int uiWriterThread;
            volatile unsigned int uiLock;
        };
        volatile unsigned __int64 mPair;
    };
};

struct ShapeManager
{
    unsigned int unused;
    ConvexKey ConvexShapeIndicesA[10];
    char pad168[4];
    ShapeRef ConvexShapesA[10];
    unsigned int uiCurrentConvexSlot;
    CapsuleKey CapsuleShapeIndicesA[10];
    char pad2dc[4];
    ShapeRef CapsuleShapesA[10];
    unsigned int uiCurrentCapsuleSlot;
    ReadWriteLock Lock;
};
#pragma pack(pop)

// bhkCharacterControllerShapeManager::bhkCharacterControllerShapeManager  // src: PDB 1.10.155
ShapeManager* bhkCharacterControllerShapeManager_ctor(ShapeManager* self)
{
    DAT_146543e80 = (unsigned __int64)self;

    self->ConvexShapesA[0].m_pntr = nullptr;
    self->ConvexShapesA[1].m_pntr = nullptr;
    self->ConvexShapesA[2].m_pntr = nullptr;
    self->ConvexShapesA[3].m_pntr = nullptr;
    self->ConvexShapesA[4].m_pntr = nullptr;
    self->ConvexShapesA[5].m_pntr = nullptr;
    self->ConvexShapesA[6].m_pntr = nullptr;
    self->ConvexShapesA[7].m_pntr = nullptr;
    self->ConvexShapesA[8].m_pntr = nullptr;
    self->ConvexShapesA[9].m_pntr = nullptr;
    self->uiCurrentConvexSlot = 0;

    self->CapsuleShapesA[0].m_pntr = nullptr;
    self->CapsuleShapesA[1].m_pntr = nullptr;
    self->CapsuleShapesA[2].m_pntr = nullptr;
    self->CapsuleShapesA[3].m_pntr = nullptr;
    self->CapsuleShapesA[4].m_pntr = nullptr;
    self->CapsuleShapesA[5].m_pntr = nullptr;
    self->CapsuleShapesA[6].m_pntr = nullptr;
    self->CapsuleShapesA[7].m_pntr = nullptr;
    self->CapsuleShapesA[8].m_pntr = nullptr;
    self->CapsuleShapesA[9].m_pntr = nullptr;
    self->uiCurrentCapsuleSlot = 0;

    ReadWriteLock* pLock = BSReadWriteLock_ctor(&self->Lock);
    void* dest = self->ConvexShapeIndicesA;
    int fill = 0;
    unsigned int count = 0x168;
    (void)pLock->mPair;
    hkString_memSet(dest, fill, count);
    hkString_memSet(self->CapsuleShapeIndicesA, 0, 0x118);
    return self;
}
}   // namespace f4m_141da1710

// @f4 0x141da1850
// bhkNPCollisionObjectUnlinked::bhkNPCollisionObjectUnlinked   bhknpcollisionobject.h:360
namespace f4m_141da1860 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned short u18;
	char pad1a[0x6];
	unsigned __int64 u20;
	unsigned int u28;
};
void NiCollisionObject_ctor(Object* apThis);
extern void* DAT_142e3e2d8[];

Object* bhkNPCollisionObjectUnlinked_ctor(Object* apThis)
{
	NiCollisionObject_ctor(apThis);
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->pVtable = DAT_142e3e2d8;
	apThis->u28 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_141da1860

// @f4 0x141da1980
// BSScrapArray<hknpBody const *>::~BSScrapArray<hknpBody const *>
namespace f4m_141da1990 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141da1990

// @f4 0x141da19c0
// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141da19d0 {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkCharacterMoveFinishEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141da19d0

// @f4 0x141da1a00
// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141da1a10 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141da1a10

// @f4 0x141da1a40
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141da1a50 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkNonSupportContactEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141da1a50

// @f4 0x141da1a80
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::~BSTArray<hknpBody const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141da1a90 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141da1a90

// @f4 0x141da1ab0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::~BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141da1ac0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class bhkNPCollisionObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>
struct NiPointerbhkNPCollisionObjectArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerbhkNPCollisionObjectArray::BSTArray_dtor_5()
{
    if (data) {
        NiPointer<bhkNPCollisionObject>* items = (NiPointer<bhkNPCollisionObject>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<bhkNPCollisionObject>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_141da1ac0

// @f4 0x141da1b30
// BSTEventSource<bhkCharacterMoveFinishEvent>::~BSTEventSource<bhkCharacterMoveFinishEvent>
namespace f4m_141da1b40 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141da1b40

// @f4 0x141da1bd0
// BSTEventSource<bhkCharacterStateChangeEvent>::~BSTEventSource<bhkCharacterStateChangeEvent>
namespace f4m_141da1be0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void DestroyArrays();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::DestroyArrays()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_141da1be0

// @f4 0x141da1c70
// BSTEventSource<bhkNonSupportContactEvent>::~BSTEventSource<bhkNonSupportContactEvent>
namespace f4m_141da1c80 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141da1c80

// @f4 0x141da1d40
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:1024
namespace f4m_141da1d50 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141da1d50

// @f4 0x141da1ea0
// hkRefPtr<bhkCharacterState>::~hkRefPtr<bhkCharacterState>   hkrefptr.inl:61
namespace f4m_141da1eb0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1eb0

// @f4 0x141da1f00
// hkRefPtr<hknpCapsuleShape>::~hkRefPtr<hknpCapsuleShape>   hkrefptr.inl:61
namespace f4m_141da1f10 {
struct FUN_141da1f10_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

// Drops a reference held by the pointer: atomically decrements the low 16-bit count and destroys the object at zero.
void hkRefPtr_dtor_2(FUN_141da1f10_Object** pointer)
{
    FUN_141da1f10_Object* object = *pointer;
    if (object && *((uint16_t*)&object->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = object->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            object->Destroy();
        }
    }
    *pointer = 0;
}
}   // namespace f4m_141da1f10

// @f4 0x141da1f60
// hkRefPtr<hknpCharacterStateManager>::~hkRefPtr<hknpCharacterStateManager>   hkrefptr.inl:61
namespace f4m_141da1f70 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_3(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1f70

// @f4 0x141da1fc0
// hkRefPtr<hknpConvexShape>::~hkRefPtr<hknpConvexShape>   hkrefptr.inl:61
namespace f4m_141da1fd0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_4(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1fd0

// @f4 0x141da2020
// `anonymous namespace'::FindCharacterWorldObjFunctor::~FindCharacterWorldObjFunctor
namespace f4m_141da2030 {
extern "C" {
    void BSTArray_dtor_5(void* param);
}

struct RefCounted {
    void* vtable;
    int32_t refCount;
    uint32_t pad;
};

struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void FindCharacterWorldObjFunctor_dtor(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    BSTArray_dtor_5(self);
}
}   // namespace f4m_141da2030

// @f4 0x141da2050
// bhkCharacterControllerShapeManager::~bhkCharacterControllerShapeManager
namespace f4m_141da2060 {
struct Res {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void Destroy();
    union { volatile long refs; struct { unsigned short count; unsigned short flags; } parts; };
};
extern void* DAT_146543e80;
inline void Release(Res* r) {
    if (r && r->parts.flags != 0) {
        long old, nv;
        do {
            old = r->refs;
            nv = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&r->refs, nv, old) != old);
        if ((unsigned short)nv == 0) r->Destroy();
    }
}
struct Owner {
    char pad[0x170]; Res* listA[10]; char pad2[0x2e0 - 0x1c0]; Res* listB[10];
    void bhkCharacterControllerShapeManager_dtor();
};
void Owner::bhkCharacterControllerShapeManager_dtor() {
    { Res** p = listB + 10; int i = 9; do { --p; Release(*p); *p = 0; } while (--i >= 0); }
    { Res** p = listA + 10; int i = 9; do { --p; Release(*p); *p = 0; } while (--i >= 0); }
    DAT_146543e80 = 0;
}
}   // namespace f4m_141da2060

// @f4 0x141da21b0
// DamageImpactData::operator new   bhkcharactercontroller.h:135
namespace f4m_141da21c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DamageImpactData_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141da21c0

// @f4 0x141da2200
// bhkQuadOrientationController::operator new   bhkquadorientationcontroller.h:26
namespace f4m_141da2210 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* bhkQuadOrientationController_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141da2210

// @f4 0x141da2260
// hknpCharacterState::operator new   hknpcharacterstate.h:49
namespace f4m_141da2270 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpCharacterState_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141da2270

// @f4 0x141da2290
// hknpCharacterStateManager::operator new   hknpcharacterstatemanager.h:25
namespace f4m_141da22a0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpCharacterStateManager_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141da22a0

// @f4 0x141da22c0
// DamageImpactData::operator delete   bhkcharactercontroller.h:135
namespace f4m_141da22d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DamageImpactData_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141da22d0

// @f4 0x141da2300
// bhkCharacterController::operator delete   bhkcharactercontroller.h:474
namespace f4m_141da2310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkCharacterController_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141da2310

// @f4 0x141da2340
// bhkCharacterControllerCinfo::operator delete   bhkcharactercontroller.h:171
namespace f4m_141da2350 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkCharacterControllerCinfo_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141da2350

// @f4 0x141da2380
// hknpBSMoveLimitModifier::operator delete   bhkcharactercontroller.h:150
namespace f4m_141da2390 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpBSMoveLimitModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141da2390

// @f4 0x141da23c0
// hknpCharacterState::operator delete   hknpcharacterstate.h:49
namespace f4m_141da23d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct IndexedObject;

// Per-thread handler reached through the thread's TLS block.
class IndexedObjectHandler
{
public:
    virtual ~IndexedObjectHandler();
    virtual void Unk01();
    virtual void Handle(IndexedObject* object, uint32_t index);
};

struct ThreadBlock
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    IndexedObjectHandler* handler;
};

struct IndexedObject
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t index;

    void hknpCharacterState_op_delete(size_t defaultIndex);
};

// Passes the object to the thread's handler with its own index, or the given one when it has none.
void IndexedObject::hknpCharacterState_op_delete(size_t defaultIndex)
{
    size_t used = defaultIndex;
    if (index != 0xFFFF)
        used = index;
    ThreadBlock* block = static_cast<ThreadBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    block->handler->Handle(this, static_cast<uint32_t>(used));
}
}   // namespace f4m_141da23d0

// @f4 0x141da2410
// hkRefPtr<hknpCapsuleShape>::operator=   hkrefptr.inl:109
namespace f4m_141da2420 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141da2420

// @f4 0x141da24a0
// hkRefPtr<hknpCharacterStateManager>::operator=   hkrefptr.inl:109
namespace f4m_141da24b0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_2(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141da24b0

// @f4 0x141da2530
// hkRefPtr<hknpConvexShape>::operator=   hkrefptr.inl:109
namespace f4m_141da2540 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_3(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141da2540

// @f4 0x141da25c0
// hkRefPtr<hknpShape>::operator=   hkrefptr.inl:73
namespace f4m_141da25d0 {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr_141da25d0 {
    RefCountedObject* object;
};

void hkRefPtr_op_assign_4(RefPtr_141da25d0* self, RefPtr_141da25d0* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace f4m_141da25d0

// @f4 0x141da2880
// BSContainer::HashMapDeleter<bhkNPCollisionObject *,DamageImpactData *>::operator()   bsthashmaputils.h:36
namespace f4m_141da2890 {
struct Arg2;
class Type1_30;

struct Arg2
{
	char pad00[0x30];
	Type1_30* p30;
};

class Type1_30
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_HashMapDeleter_op_call(void*, void*, Arg2* apArg2)
{
	if (apArg2)
	{
	Type1_30* v0 = apArg2->p30;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg2, true);
	}
	return 1;
}
}   // namespace f4m_141da2890

// @f4 0x141da28e0
// `anonymous namespace'::FindCharacterWorldObjFunctor::operator()   bhkcharactercontroller.cpp:679
namespace f4m_141da28f0 {
// src: PC_PDB_2019 0x141da28f0

namespace BSVisit
{
enum BSVisitControl
{
    BSVC_Continue = 0,
    BSVC_Skip = 1,
    BSVC_Abort = 2
};
}

class BSScrapArrayAllocator
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* p);

    T* pObject;
};

class CFilter
{
public:
    CFilter();
    unsigned int uiFilterInfo;
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U>
    unsigned int Add(U item);

    void* data;
    unsigned int size;
    unsigned int capacity;
};

class hknpShape
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual unsigned int GetShapeType() const;

    unsigned __int64 m_pad08;
    unsigned __int64 m_pad10;
    unsigned __int64 m_typeId;
    unsigned __int64 m_pad20;
    unsigned __int64 m_pad28;
    hknpShape* pChild;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
    const hknpShape* GetShape() const;
};

extern unsigned int bhkCharacterController_uiBumperMaterialIDS;

class FindCharacterWorldObjFunctor
{
public:
    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apColObj);

    BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator> CollisionObjects;
    unsigned __int64 m_pad10;
    unsigned __int64 m_pad18;
    NiPointer<bhkNPCollisionObject> spFoundObject;
    bool bFoundMultiple;
    bool bFoundNothing;
};

BSVisit::BSVisitControl FindCharacterWorldObjFunctor::operator()(bhkNPCollisionObject* apColObj)
{
    if ((apColObj->GetCollisionFilterInfo().uiFilterInfo & 0x7F) != 0x1E)
        return BSVisit::BSVC_Continue;

    const hknpShape* pShape = apColObj->GetShape();

    if (!pShape || pShape->m_typeId != (unsigned __int64)bhkCharacterController_uiBumperMaterialIDS)
    {
        CollisionObjects.Add(apColObj);
        return BSVisit::BSVC_Continue;
    }

    if (pShape->GetShapeType() == 3 ||
        (pShape->GetShapeType() == 11 && pShape->pChild && pShape->pChild->GetShapeType() == 3))
    {
        if (spFoundObject.pObject)
            bFoundMultiple = true;
        else
            spFoundObject = apColObj;

        return BSVisit::BSVC_Continue;
    }

    bFoundNothing = true;

    return BSVisit::BSVC_Continue;
}
}   // namespace f4m_141da28f0

// @f4 0x141da29e0
// BSTScatterTableEntry<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141da29f0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141da29f0

// @f4 0x141da2a30
// DamageImpactData::`scalar deleting destructor'
namespace f4m_141da2a40 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// A reference counted object whose Release is the second virtual.
// src: reasoned name
struct RefCounted {
    virtual void Destroy(uint32_t flags);  // slot 0
    virtual void Release();                // slot 1
    volatile long refCount;                // +0x08
};

// The object being destroyed; its payload sits at +0x30.
// src: reasoned name
struct Owned {
    char pad0[0x30];
    RefCounted* payload;  // +0x30
};

// Destroys the object, releasing its payload and freeing the memory.
// src: reasoned name
void* DeleteOwned(Owned* self, uint32_t flags)
{
    RefCounted* payload = self->payload;
    if (payload != NULL) {
        if (_InterlockedDecrement(&payload->refCount) == 0)
            payload->Release();
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_141da2a40

// @f4 0x141da2aa0
// bhkCharacterController::`scalar deleting destructor'
namespace f4m_141da2ab0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterController_dtor(void*, int);

void* bhkCharacterController_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharacterController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141da2ab0

// @f4 0x141da2b00
// bhkCharacterControllerCinfo::`scalar deleting destructor'
namespace f4m_141da2b10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterControllerCinfo_dtor(void*, int);

void* bhkCharacterControllerCinfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharacterControllerCinfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141da2b10

// @f4 0x141da2b60
// bhkCharacterControllerShapeManager::`scalar deleting destructor'
namespace f4m_141da2b70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterControllerShapeManager_dtor(void*, int);

void* bhkCharacterControllerShapeManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharacterControllerShapeManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141da2b70

// @f4 0x141da2bc0
// bhkCharacterState::`scalar deleting destructor'
namespace f4m_141da2bd0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterState; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterState(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141da2bd0

// @f4 0x141da2c20
// bhkCharacterStateClimbing::`scalar deleting destructor'
namespace f4m_141da2c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter thread-local index

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    char m_stackState[0x58];
    hkMemoryAllocator* m_heap;
};

// src: reasoned name (scalar deleting destructor of a Havok referenced object freed to the thread's heap with its
// recorded size)
hkReferencedObject* hkReferencedObject141da2c30_ScalarDeletingDestructor(hkReferencedObject* object, unsigned int flags)
{
    object->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        int numBytes = object->m_memSizeAndFlags == 0xffff ? sizeof(hkReferencedObject) : object->m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(object, numBytes);
    }
    return object;
}
}   // namespace f4m_141da2c30

// @f4 0x141da2c80
// bhkCharacterStateFlying::`scalar deleting destructor'
namespace f4m_141da2c90 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateFlying; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateFlying(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141da2c90

// @f4 0x141da2ce0
// bhkICharOrientationController::`scalar deleting destructor'
namespace f4m_141da2cf0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController() {}

    bhkICharOrientationController* bhkICharOrientationController_scalar_deleting_destructor(uint32_t destructionFlags);
};

bhkICharOrientationController* bhkICharOrientationController::bhkICharOrientationController_scalar_deleting_destructor(uint32_t destructionFlags)
{
    this->bhkICharOrientationController::~bhkICharOrientationController();
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141da2cf0

// @f4 0x141da2d30
// hknpBSMoveLimitModifier::`scalar deleting destructor'
namespace f4m_141da2d40 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142cbe828[];
extern uint64_t DAT_1459d6df0;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSMoveLimitModifier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  DAT_1459d6df0 = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cbe828);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141da2d40

// @f4 0x141da2d80
// hknpCharacterState::`scalar deleting destructor'
namespace f4m_141da2d90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141da2d90(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141da2d90

// @f4 0x141da2de0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141da2df0 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.


// Gamebryo's intrusive count (+8) and its smart pointer; DeleteThis is virtual slot 1.  src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    // Copy, then re-read the source (it may alias), count, and store again: the game's code (0x141da2df0).
    NiPointer(const NiPointer& aRhs) : object(aRhs.object)
    {
        T* p = aRhs.object;
        if (p) {
            p->IncRefCount();
        }
        object = p;
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class bhkNPCollisionObject : public NiRefObject {
};

// src: PC_PDB_2019 0x141da2df0
template uint32_t BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::Add(const NiPointer<bhkNPCollisionObject>&);
}   // namespace f4m_141da2df0

// @f4 0x141da2e70
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141da2e80 {
class BSScrapArrayAllocator {
public:
    void* pAllocator;     // 00
    void* data;           // 08
    uint32_t capacity;    // 10
};
template <class T> class NiPointer { public: T* m_pObject; };
class bhkNPCollisionObject;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    uint32_t AddUninitialized();
};

// src: PC_PDB_2019 0x141da2e80
template <>
uint32_t BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::AddUninitialized() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    return BSTArrayBase::AddUninitialized(kFunctor, uiCapacity, sizeof(NiPointer<bhkNPCollisionObject>));
}
}   // namespace f4m_141da2e80

// @f4 0x141da2ed0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141da2ee0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate(uint64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Allocate((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)argument2 * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_141da2ee0

// @f4 0x141da2f80
// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da2f90 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_141da2f90

// @f4 0x141da2fb0
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da2fc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void BSTArrayHeapAllocator_Deallocate(Object*, unsigned char);

void BSTArray_Clear_2(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m0 != 0)
    {
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m10 = 0;
    }
}
}   // namespace f4m_141da2fc0

// @f4 0x141da2fe0
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da2ff0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void BSScrapArrayAllocator_Deallocate(Object*, unsigned char);

void BSTArray_Clear_3(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m8 != 0)
    {
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace f4m_141da2ff0

// @f4 0x141da3010
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da3020 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSScrapArrayAllocator_Deallocate(Object*);

void BSTArray_Clear_4(Object* apArg1, unsigned char apArg2)
{
    Object2* value7 = (Object2*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value6 = (Object2*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m8;
            int value2 = apArg1->m18;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1);
        }
        apArg1->m18 = 0;
        value7 = value6;
    }
}
}   // namespace f4m_141da3020

// @f4 0x141da3d70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141da3d80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_141da3d80

// @f4 0x141da3df0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141da3e00 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();  // 08
	void DecRefCount()
	{
		if (_InterlockedDecrement(&m_uiRefCount) == 0)
			DeleteThis();
	}
	long m_uiRefCount;  // 08
};

template <class T> class NiPointer
{
public:
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	T* m_pObject;
};

class bhkNPCollisionObject : public NiRefObject {};

class BSScrapArrayAllocator
{
public:
	void* pScrapHeap;  // 00
	void* pData;       // 08
	uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
	void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
	uint32_t uiSize;
};

// src: PC_PDB_2019 0x141da3e00
template <>
void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
	NiPointer<bhkNPCollisionObject>* pItem = static_cast<NiPointer<bhkNPCollisionObject>*>(pData) + aiStartIndex;
	if (aiCount) {
		size_t i = aiCount;
		do {
			pItem->~NiPointer<bhkNPCollisionObject>();
			++pItem;
		} while (--i);
	}
}
}   // namespace f4m_141da3e00

// @f4 0x141da3ec0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:301
namespace f4m_141da3ed0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141da3ed0

// @f4 0x141da3f40
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:1133
namespace f4m_141da3f50 {
void BSCRC32_GenerateCRC_2(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141da3f50

// @f4 0x141da4470
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:236
namespace f4m_141da4480 {
template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;   // 10
};
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType EntryType;
    EntryType* GetNewEntry(EntryType* apTable);
    uint32_t uiPad0;        // 00
    uint32_t uiSize;        // 04
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;    // 0c
};
class bhkNPCollisionObject;
struct DamageImpactData;
typedef BSTScatterTableTraits<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage> >, 8> ImpactTraits;

// src: PC_PDB_2019 0x141da4480
template <>
ImpactTraits::EntryType* BSTScatterTableKernel<ImpactTraits>::GetNewEntry(EntryType* apTable) {
    EntryType* pEntry = 0;
    if (uiFree != 0) {
        const uint32_t uiMask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & uiMask;
            EntryType* p = &apTable[uiLastFree];
            if (!p->pNext)
                pEntry = p;
        } while (!pEntry);
        --uiFree;
    }
    return pEntry;
}
}   // namespace f4m_141da4480

// @f4 0x141da4870
// BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::Hash   bstscattertable.h:1634
namespace f4m_141da4880 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141da4880

// @f4 0x141da48f0
// BSTSingletonSDM<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141da4900 {
extern unsigned char DAT_146543ea0[];
extern void* DAT_146543e80;
void* bhkCharacterControllerShapeManager_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_146543e80 == 0)
    {
        DAT_146543e80 = bhkCharacterControllerShapeManager_ctor(DAT_146543ea0);
    }
}
}   // namespace f4m_141da4900

// @f4 0x141da4950
// BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_141da4960 {
extern unsigned char DAT_146543ea0[];
extern void* DAT_146543e80;
void* bhkCharacterControllerShapeManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_146543e80 == 0)
    {
        DAT_146543e80 = bhkCharacterControllerShapeManager_ctor(DAT_146543ea0);
    }
}
}   // namespace f4m_141da4960

// @f4 0x141da49b0
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141da49c0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void*, void*, int, int);

void BSTArray_InitialReserve(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, apArg2, 8);
}
}   // namespace f4m_141da49c0

// @f4 0x141da4a40
// BSTSingletonSDM<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141da4a50 {
extern void* DAT_146543e80;
void bhkCharacterControllerShapeManager_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_146543e80 != 0)
    {
        bhkCharacterControllerShapeManager_dtor(DAT_146543e80);
        DAT_146543e80 = 0;
    }
}
}   // namespace f4m_141da4a50

// @f4 0x141da4a70
// BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_141da4a80 {
extern void* DAT_146543e80;
void bhkCharacterControllerShapeManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_146543e80 != 0)
    {
        bhkCharacterControllerShapeManager_dtor(DAT_146543e80);
        DAT_146543e80 = 0;
    }
}
}   // namespace f4m_141da4a80

// @f4 0x141da4aa0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:148
namespace f4m_141da4ab0 {
// Empty stub: returns immediately without touching any state.
void BSTScatterTableKernel_NoOpFunctor() {
}
}   // namespace f4m_141da4ab0

// @f4 0x141da4ab0
// bhkCharacterControllerCinfo::QAVObject   bhkcharactercontroller.h:294
namespace f4m_141da4ac0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *bhkCharacterControllerCinfo_QAVObject();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::bhkCharacterControllerCinfo_QAVObject()
{
    return form;
}
}   // namespace f4m_141da4ac0

// @f4 0x141da4ac0
// bhkCharacterControllerCinfo::QAcrobatics   bhkcharactercontroller.h:204
namespace f4m_141da4ad0 {
// Unknown class; bhkCharacterControllerCinfo_QAcrobatics returns the float stored at offset 0x20.  src: placeholder
struct Unk_140563960
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   unk10;
    int   unk14;
    int   unk18;
    int   unk1C;
    float unk20;
};

float bhkCharacterControllerCinfo_QAcrobatics(Unk_140563960* object)
{
    return object->unk20;
}
}   // namespace f4m_141da4ad0

// @f4 0x141da4ad0
// bhkCharacterController::QActorHeight   bhkcharactercontroller.inl:16
namespace f4m_141da4ae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x348];
    float m348; // +0x348
};


float bhkCharacterController_QActorHeight(Object* apArg1)
{
    return apArg1->m348;
}
}   // namespace f4m_141da4ae0

// @f4 0x141da4ae0
// bhkCharacterControllerCinfo::QActorHeight   bhkcharactercontroller.h:320
namespace f4m_141da4af0 {
struct Record_141da4af0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    float value;
};
float bhkCharacterControllerCinfo_QActorHeight(const Record_141da4af0* record)
{
    return record->value;
}
}   // namespace f4m_141da4af0

// @f4 0x141da4af0
// BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::QBuffer   bstsingleton.h:212
namespace f4m_141da4b00 {
extern unsigned char DAT_146543ea0[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer()
{
    return DAT_146543ea0;
}
}   // namespace f4m_141da4b00

// @f4 0x141da4b00
// BSTSingletonSDMOpStaticBuffer<hknpBSMoveLimitModifier>::QBuffer   bstsingleton.h:212
namespace f4m_141da4b10 {
extern unsigned char DAT_146543e90[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer_2()
{
    return DAT_146543e90;
}
}   // namespace f4m_141da4b10

// @f4 0x141da4b10
// bhkCharacterController::QBumpedForce   bhkcharactercontroller.inl:116
namespace f4m_141da4b20 {
struct Object;

struct Object
{
    uint8_t pad0[0x398];
    float m398; // +0x398
};


float bhkCharacterController_QBumpedForce(Object* apArg1)
{
    return apArg1->m398;
}
}   // namespace f4m_141da4b20

// @f4 0x141da4b20
// `anonymous namespace'::FindCharacterWorldObjFunctor::QBumper   bhkcharactercontroller.cpp:673
namespace f4m_141da4b30 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FindCharacterWorldObjFunctor_QBumper();
};

// FindCharacterWorldObjFunctor_QBumper: returns the pointer stored at offset 0x20 of the object.
void * Object20::FindCharacterWorldObjFunctor_QBumper()
{
    return this->unk20;
}
}   // namespace f4m_141da4b30

// @f4 0x141da4b30
// bhkCharacterController::QBumperMaterial   bhkcharactercontroller.h:930
namespace f4m_141da4b40 {
extern unsigned int bhkCharacterController_uiBumperMaterialIDS;
unsigned int bhkCharacterController_QBumperMaterial()
{
    return bhkCharacterController_uiBumperMaterialIDS;
}
}   // namespace f4m_141da4b40

// @f4 0x141da4b40
// bhkCharacterControllerCinfo::QCalculateRotationCenter   bhkcharactercontroller.h:325
namespace f4m_141da4b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x97];
    unsigned char m97; // +0x97
};


int bhkCharacterControllerCinfo_QCalculateRotationCenter(Object* apArg1)
{
    return apArg1->m97;
}
}   // namespace f4m_141da4b50

// @f4 0x141da4b50
// bhkCharacterControllerCinfo::QCenter   bhkcharactercontroller.h:316
namespace f4m_141da4b60 {
// Object whose stored float this getter returns; fields named at their offsets.
struct Unk42B310 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float unk48;
    float unk4c;
    float unk50;
};

static_assert(offsetof(Unk42B310, unk50) == 0x50, "field offset");

// Returns the float stored at offset 0x50.
float bhkCharacterControllerCinfo_QCenter(const Unk42B310* obj)
{
    return obj->unk50;
}
}   // namespace f4m_141da4b60

// @f4 0x141da4b60
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::QContainsKey   bsthashmap.h:216
namespace f4m_141da4b70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_141da4b70

// @f4 0x141da4b70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:360
namespace f4m_141da4b80 {
struct BSTScatterTableEntryUnsignedFloat {
    uint32_t key;
    uint32_t pad04;
    BSTScatterTableEntryUnsignedFloat* next;
};

struct BSTScatterTableKernelUnsignedFloat {
    uint8_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntryUnsignedFloat* pTerminator;

    bool QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x141da4b80
bool BSTScatterTableKernelUnsignedFloat::QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntryUnsignedFloat const* result = 0;
    if (apTable) {
        BSTScatterTableEntryUnsignedFloat const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_141da4b80

// @f4 0x141da4bc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1138
namespace f4m_141da4bd0 {
extern "C" void BSCRC32_GenerateCRC_3(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_uint_float_8 {
    uint32_t key;
    float value;
    BSTScatterTableEntry_uint_float_8* next;
};

struct BSTScatterTableBase_uint_float_8 {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    BSTScatterTableEntry_uint_float_8* sentinel;
    uint8_t pad18[8];
    BSTScatterTableEntry_uint_float_8* pTable;

    bool QContainsKeyImpl(const uint32_t& aKey) const;
};

// src: PC_PDB_2019 0x141da4bd0
bool BSTScatterTableBase_uint_float_8::QContainsKeyImpl(const uint32_t& aKey) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_3(&hash, aKey, 0);
    BSTScatterTableEntry_uint_float_8* result = nullptr;
    if (pTable) {
        BSTScatterTableEntry_uint_float_8* entry = pTable + ((capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_141da4bd0

// @f4 0x141da4e00
// bhkCharacterController::QUseZ   bhkcharactercontroller.h:620
namespace f4m_141da4e10 {
// src: PC_PDB_2019 0x141da4e10
// bhkCharacterController::QUseZ

class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        STATE_DEFAULT = 0,
        STATE_QUERY = 4,
        STATE_LAST = 6
    };
};

class hknpCharacterContext
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

class bhkCharacterController
{
public:
    bool QUseZ() const;

private:
    unsigned char m_state[0x2A0];
    hknpCharacterContext Context;   // 0x2A0
};

bool bhkCharacterController::QUseZ() const
{
    const hknpCharacterState::hknpCharacterStateType state = Context.getState();
    return state >= hknpCharacterState::STATE_QUERY && state <= hknpCharacterState::STATE_LAST;
}
}   // namespace f4m_141da4e10

// @f4 0x141da4e20
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:916
namespace f4m_141da4e30 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class bhkNPCollisionObject;

// src: PC_PDB_2019
struct DamageImpactData;

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};



// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x141da4e30
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace f4m_141da4e30

// @f4 0x141da4f30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::RemoveAt   bsthashmap.h:410
namespace f4m_141da4f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(Object* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(&apArg1->m8, apArg2);
    return apArg2;
}
}   // namespace f4m_141da4f40

// @f4 0x141da4f70
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141da4f80 {
extern "C" bool BSTArrayBase_SetAllocSize(void* self, void* functor, unsigned int n, unsigned int allocSize, unsigned int elemSize);
extern "C" char DAT_142c49db8;

struct Functor
{
    void* m_vtable;
    void* m_owner;
};

class BSTArray
{
public:
    bool SetAllocSize(unsigned int allocSize);
    char m_pad[0x10];
    unsigned int m_size;
};

// src: PC_PDB_2019 0x141da4f80
bool BSTArray::SetAllocSize(unsigned int allocSize)
{
    unsigned int n = m_size;
    void* vt = &DAT_142c49db8;
    Functor f;
    f.m_vtable = vt;
    f.m_owner = this;
    return BSTArrayBase_SetAllocSize((char*)this + 0x18, &f, n, allocSize, 8);
}
}   // namespace f4m_141da4f80

// @f4 0x141da4fc0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:370
namespace f4m_141da4fd0 {
struct ScatterEntry_141da4fd0 {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry_141da4fd0* next;
};

struct ScatterTable_141da4fd0;
extern ScatterEntry_141da4fd0* BSTScatterTableKernel_GetNewEntry(ScatterTable_141da4fd0* table, ScatterEntry_141da4fd0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141da4fd0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141da4fd0* sentinel;

    bool SetAt(ScatterEntry_141da4fd0* entries, uint32_t hash, ScatterEntry_141da4fd0* srcEntry);
};

// src: PC_PDB_2019 0x141da4fd0
bool ScatterTable_141da4fd0::SetAt(ScatterEntry_141da4fd0* entries, uint32_t hash, ScatterEntry_141da4fd0* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141da4fd0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141da4fd0), srcEntry, sizeof(ScatterEntry_141da4fd0));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141da4fd0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
            ScatterEntry_141da4fd0* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141da4fd0), srcEntry, sizeof(ScatterEntry_141da4fd0));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141da4fd0), entry, sizeof(ScatterEntry_141da4fd0));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141da4fd0), srcEntry, sizeof(ScatterEntry_141da4fd0));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141da4fd0

// @f4 0x141da5110
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:1077
namespace f4m_141da5120 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_141da5120

// @f4 0x141da5280
// hkArrayBase<hknpBSMaterial>::_pushBack   hkarray.inl:274
namespace f4m_141da5290 {
extern void* DAT_142e425a8;

void hkArrayUtil_reserveMore(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry_141da5290 {
    void* vtable;                      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
    uint32_t unk18;                    
};

struct hknpBSMaterialTable_141da5290 {
    void* entries;                     
    int32_t count;                     
    uint32_t capacityBits;             
};

struct hknpBSMaterialSource_141da5290 {
    uint32_t unk00;                    
    uint32_t unk04;                    
    uint32_t unk08;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
};

void hkArrayBase_pushBack(hknpBSMaterialTable_141da5290* table, void* lock, hknpBSMaterialSource_141da5290* source)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        hkArrayUtil_reserveMore(lock, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry_141da5290* entry =
        (hknpBSMaterialEntry_141da5290*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &DAT_142e425a8;
        entry->unk10 = source->unk10;
        entry->unk14 = source->unk14;
    }
    table->count++;
}
}   // namespace f4m_141da5290

// @f4 0x141da52f0
// hkArrayBase<hknpShapeInstance>::_reserve   hkarray.inl:76
namespace f4m_141da5300 {
struct HashSlot_141da5300
{
    uint32_t value;
};

struct HashTable_141da5300
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141da5300* slot, void* key, HashTable_141da5300* table, int capacity, int mode);

HashSlot_141da5300* hkArrayBase_reserve(HashTable_141da5300* table, HashSlot_141da5300* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141da5300

// @f4 0x141da5500
// hknpCharacterState::enterState   hknpcharacterstate.h:61
namespace f4m_141da5510 {
// Empty stub: returns immediately without touching any state.
void hknpCharacterState_enterState() {
}
}   // namespace f4m_141da5510

// @f4 0x141da5510
// NiPointer<bhkNPCollisionObject>::getPtr   nismartpointer.h:191
namespace f4m_141da5520 {
// src: PC_PDB_2019 0x141da5520  bhkNPCollisionObject* NiPointer<bhkNPCollisionObject>::getPtr() const
struct NiPointer_getPtr
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* NiPointer_getPtr::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141da5520

// @f4 0x141da5520
// hknpCharacterState::leaveState   hknpcharacterstate.h:64
namespace f4m_141da5530 {
// Empty stub: returns immediately without touching any state.
void hknpCharacterState_leaveState() {
}
}   // namespace f4m_141da5530

// @f4 0x141da5530
// hkArray<hknpBSMaterial,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141da5540 {
extern void* hkContainerHeapAllocator_s_alloc;
extern void* DAT_142e425a8;

void hkArrayUtil_reserveMore(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry_141da5540 {
    void* vtable;                      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
    uint32_t unk18;                    
};

struct hknpBSMaterialTable_141da5540 {
    void* entries;                     
    int32_t count;                     
    uint32_t capacityBits;             
};

struct hknpBSMaterialSource_141da5540 {
    uint32_t unk00;                    
    uint32_t unk04;                    
    uint32_t unk08;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
};

void hkArray_pushBack(hknpBSMaterialTable_141da5540* table, hknpBSMaterialSource_141da5540* source)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry_141da5540* entry =
        (hknpBSMaterialEntry_141da5540*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &DAT_142e425a8;
        entry->unk10 = source->unk10;
        entry->unk14 = source->unk14;
    }
    table->count++;
}
}   // namespace f4m_141da5540

// @f4 0x141da55b0
// hkRefPtr<bhkCharacterState>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141da55c0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141da55c0

// @f4 0x141da5620
// hkArray<hknpShapeInstance,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141da5630 {
// A four-float SIMD vector whose last lane can also hold a packed integer.
union Vector4 {
    __m128 quad;
    uint32_t lanes[4];
};

// A reference-counted object: the low half of the count word is the reference count, the high half is the
// allocation size (0 for objects that are not reference counted).
struct ReferencedObject {
    virtual ~ReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void DeleteThis();  // 18

    union {
        long countWord;
        uint16_t countHalves[2];
    } refCount;  // 08
};

// A rotation in three columns and a translation in the fourth.
struct Transform {
    Vector4 columns[4];
};

// One 128-byte instance: a transform, a scale, the shared shape and two tags.
struct ShapeInstance {
    Transform transform;        // 00
    Vector4 scale;              // 40
    ReferencedObject* shape;    // 50
    uint16_t shapeTag;          // 58
    uint16_t destructionTag;    // 5A
    uint8_t padding[30];        // 5C
};

struct MemoryAllocator;

// Success or failure of a storage request.
struct ArrayResult {
    int value;
};

// The allocator arrays of this kind take their storage from.
extern MemoryAllocator hkContainerHeapAllocator_s_alloc;
// The unit-axis vectors (1,0,0,0), (0,1,0,0), (0,0,1,0), (0,0,0,1) and the all-ones vector.
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;

// Grows an array's storage to hold at least count items of itemSize bytes.
void hkArrayUtil_reserve(ArrayResult* result, MemoryAllocator* allocator, void* array, int count, int itemSize);
// Fills count bytes at dest with value.
void hkString_memSet(void* dest, int value, int count);

struct ShapeInstanceArray {
    ShapeInstance* data;   // 00
    int size;              // 08
    int capacityAndFlags;  // 0C

    void hkArray_setSize(int count);
};

// Resizes the array to count items: releases the shapes of the items past the new end and default-constructs the
// new items.
void ShapeInstanceArray::hkArray_setSize(int count)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int doubled = 2 * capacity;
        ArrayResult result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, this, count < doubled ? doubled : count, sizeof(ShapeInstance));
    }

    // Items past the new end drop their reference to the shape.
    ShapeInstance* removed = data + count;
    for (int i = size - count - 1; i >= 0; --i) {
        ReferencedObject* shape = removed[i].shape;
        if (shape && shape->refCount.countHalves[1] != 0) {
            // Atomically decrements the low 16 bits only; the last reference deletes the shape.
            long oldWord;
            long newWord;
            do {
                oldWord = shape->refCount.countWord;
                newWord = oldWord ^ ((oldWord ^ (oldWord - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&shape->refCount.countWord, newWord, oldWord) != oldWord);
            if ((uint16_t)newWord == 0) {
                shape->DeleteThis();
            }
        }
        removed[i].shape = NULL;
    }

    // New items start with an identity transform, unit scale, no shape, invalid tags and the default flags.
    int addCount = count - size;
    ShapeInstance* added = data + size;
    for (int i = 0; i < addCount; ++i) {
        ShapeInstance* instance = added + i;
        if (instance) {
            __m128 column0 = DAT_143828620;
            __m128 column1 = DAT_143828630;
            __m128 column2 = DAT_143828640;
            __m128 column3 = DAT_143828650;
            instance->transform.columns[0].quad = column0;
            instance->transform.columns[1].quad = column1;
            instance->transform.columns[2].quad = column2;
            instance->transform.columns[3].quad = column3;
            instance->scale.quad = DAT_143828480;
            ReferencedObject** shapeSlot = &instance->shape;
            *shapeSlot = NULL;
            instance->shapeTag = 0xffff;
            instance->destructionTag = 0xffff;
            // The flags live in the low 24 bits of the first column's last lane.
            instance->transform.columns[0].lanes[3] = 0x3f000040;
            hkString_memSet(instance->padding, 0, sizeof(instance->padding));
        }
    }
    size = count;
}
}   // namespace f4m_141da5630

// @f4 0x142af7b10
// `dynamic initializer for 'bhkCharacterController::DownVecSC''   bhkcharactercontroller.cpp:1211
namespace f4m_142af7b20 {
extern __m128 DAT_142d41200;
extern __m128 bhkCharacterController_DownVecSC;

// src: REASONED; Copies the static scalar value.
void init_DownVecSC() {
    bhkCharacterController_DownVecSC = DAT_142d41200;
}
}   // namespace f4m_142af7b20

// @f4 0x142af7b20
// `dynamic initializer for 'bhkCharacterController::UpVecSC''   bhkcharactercontroller.cpp:1210
namespace f4m_142af7b30 {
extern __m128 DAT_142c66a90;
extern __m128 bhkCharacterController_UpVecSC;

// src: REASONED; Copies the static scalar value.
void init_UpVecSC() {
    bhkCharacterController_UpVecSC = DAT_142c66a90;
}
}   // namespace f4m_142af7b30

// @f4 0x142af7b30
// `dynamic initializer for 'bhkCharacterController::bUseCharacterRBS''   bhkcharactercontroller.cpp:1213
namespace f4m_142af7b40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bhkCharacterController_bUseCharacterRBS;   // INISetting "bUseCharacterRB:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseCharacterRBS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCharacterRB:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseCharacterRB:HAVOK" (the key of the setting at bhkCharacterController_bUseCharacterRBS)
void InitINISetting_bUseCharacterRB_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bhkCharacterController_bUseCharacterRBS);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseCharacterRBS);
}
}   // namespace f4m_142af7b40

// @f4 0x142af7c00
// `dynamic initializer for 'bhkCharacterControllerCinfo::spDefaultConvexShape''   bhkcharactercontroller.cpp:547
namespace f4m_142af7c10 {
void destroy_spDefaultConvexShape();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spDefaultConvexShape()
{
    atexit_f(destroy_spDefaultConvexShape);
}
}   // namespace f4m_142af7c10

// @f4 0x142af7c10
// `anonymous namespace'::`dynamic initializer for 'CharNonVertSC''   bhkcharactercontroller.cpp:451
namespace f4m_142af7c20 {
extern __m128 DAT_142dd1ef0;
extern __m128 CharNonVertSC_f;

// src: REASONED; Copies the static scalar value.
void init_CharNonVertSC() {
    CharNonVertSC_f = DAT_142dd1ef0;
}
}   // namespace f4m_142af7c20

// @f4 0x142af7c20
// `anonymous namespace'::`dynamic initializer for 'bAllowCharacterBumper''   bhkcharactercontroller.cpp:715
namespace f4m_142af7c30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143853300;   // INISetting "bAllowCharacterBumper:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bAllowCharacterBumper();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowCharacterBumper:HAVOK": registers it with the INISettingCollection.
// src: STRING "bAllowCharacterBumper:HAVOK" (the key of the setting at DAT_143853300)
void InitINISetting_bAllowCharacterBumper_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143853300);
    etMemContextS = uiSaved;
    atexit_f(destroy_bAllowCharacterBumper);
}
}   // namespace f4m_142af7c30

// @f4 0x142af7c80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af7c90 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af7c90

// @f4 0x142af7ca0
// `anonymous namespace'::`dynamic initializer for 'fCheckDistanceSC''   bhkcharactercontroller.cpp:446
namespace f4m_142af7cb0 {
extern float fBS2HkScaleSC_f;
extern float fCheckDistanceSC_f;

// Derives one global setting from another at startup.
void init_fCheckDistanceSC()
{
    fCheckDistanceSC_f = fBS2HkScaleSC_f * 32.0f;
}
}   // namespace f4m_142af7cb0

// @f4 0x142af7e10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af7e20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146543e54;
extern float DAT_146543e58;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146543e54 = fBS2HkScaleSC_f;
	DAT_146543e58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af7e20

// @f4 0x142af7e40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142af7e50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_146543e44;
extern float DAT_146543e48;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_146543e44 = fHk2BSScaleSC;
	DAT_146543e48 = fHk2BSScaleSC;
}
}   // namespace f4m_142af7e50

// @f4 0x142bfff10
// `dynamic atexit destructor for 'bhkCharacterController::bUseCharacterRBS''
namespace f4m_142bfff20 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* bhkCharacterController_bUseCharacterRBS;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseCharacterRB:HAVOK" (the key of the setting at bhkCharacterController_bUseCharacterRBS)
void DestroyINISetting_bUseCharacterRB_HAVOK()
{
	bhkCharacterController_bUseCharacterRBS = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bhkCharacterController_bUseCharacterRBS));
	Setting_dtor(&bhkCharacterController_bUseCharacterRBS);
}
}   // namespace f4m_142bfff20

// @f4 0x142bfff50
// `dynamic atexit destructor for 'bhkCharacterController::fCharControllerWarpDistSqr''
namespace f4m_142bfff60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* bhkCharacterController_fCharControllerWarpDistSqr;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fCharControllerWarpDistSqr:HAVOK" (the key of the setting at bhkCharacterController_fCharControllerWarpDistSqr)
void DestroyINISetting_fCharControllerWarpDistSqr_HAVOK()
{
	bhkCharacterController_fCharControllerWarpDistSqr = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bhkCharacterController_fCharControllerWarpDistSqr));
	Setting_dtor(&bhkCharacterController_fCharControllerWarpDistSqr);
}
}   // namespace f4m_142bfff60

// @f4 0x142bfff90
// `dynamic atexit destructor for 'bhkCharacterControllerCinfo::spDefaultConvexShape''
namespace f4m_142bfffa0 {
class RefObject_142bfffa0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142bfffa0* bhkCharacterControllerCinfo_spDefaultConvexShape;

// Releases the reference held at 0x146543e10 and clears it.
void destroy_spDefaultConvexShape()
{
    if (bhkCharacterControllerCinfo_spDefaultConvexShape) {
        bhkCharacterControllerCinfo_spDefaultConvexShape->RemoveReference();
    }
    bhkCharacterControllerCinfo_spDefaultConvexShape = 0;
}
}   // namespace f4m_142bfffa0

// @f4 0x142bffff0
// `bhkCharacterController::InitSDM'::`2'::`dynamic atexit destructor for 'BumperMaterialName''
namespace f4m_142c00000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BumperMaterialName_f;
void BSFixedString_dtor(void *object);

void InitSDM_2_destroy_BumperMaterialName() { BSFixedString_dtor(&BumperMaterialName_f); }
}   // namespace f4m_142c00000

// @f4 0x142c00000
// `anonymous namespace'::`dynamic atexit destructor for 'bAllowCharacterBumper''
namespace f4m_142c00010 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143853300;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAllowCharacterBumper:HAVOK" (the key of the setting at DAT_143853300)
void DestroyINISetting_bAllowCharacterBumper_HAVOK()
{
	DAT_143853300 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143853300));
	Setting_dtor(&DAT_143853300);
}
}   // namespace f4m_142c00010

// @f4 0x142c00040
// `anonymous namespace'::`dynamic atexit destructor for 'fGoodPosCastCheckDepthS''
namespace f4m_142c00050 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143853330;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fGoodPosCastCheckDepth:HAVOK" (the key of the setting at DAT_143853330)
void DestroyINISetting_fGoodPosCastCheckDepth_HAVOK()
{
	DAT_143853330 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143853330));
	Setting_dtor(&DAT_143853330);
}
}   // namespace f4m_142c00050

// @f4 0x142c00080
// `anonymous namespace'::`dynamic atexit destructor for 'fGoodPosCheckDepthS''
namespace f4m_142c00090 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143853318;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fGoodPosCheckDepth:HAVOK" (the key of the setting at DAT_143853318)
void DestroyINISetting_fGoodPosCheckDepth_HAVOK()
{
	DAT_143853318 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143853318));
	Setting_dtor(&DAT_143853318);
}
}   // namespace f4m_142c00090

// @f4 0x142c000c0
// `anonymous namespace'::`dynamic atexit destructor for 'fStepHeightModifier''
namespace f4m_142c000d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143853348;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fStepHeightModifier:HAVOK" (the key of the setting at DAT_143853348)
void DestroyINISetting_fStepHeightModifier_HAVOK()
{
	DAT_143853348 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143853348));
	Setting_dtor(&DAT_143853348);
}
}   // namespace f4m_142c000d0
