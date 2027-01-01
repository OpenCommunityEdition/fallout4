#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141891de0
// hkPseudoRandomGenerator::getRandomRotation   hkpseudorandomgenerator.cpp:35
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141891df0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkPseudoRandomGenerator {
public:
	float getRandReal01();
	void getRandomRotation(hkQuaternionf& rotOut);

	unsigned int m_seed;
	unsigned int m_current;
};

// src: PC_PDB_2019 0x141891df0
void hkPseudoRandomGenerator::getRandomRotation(hkQuaternionf& rotOut)
{
	hkVector4f v;
	v(0) = getRandReal01() * 2.0f - 1.0f;
	v(1) = getRandReal01() * 2.0f - 1.0f;
	v(2) = getRandReal01() * 2.0f - 1.0f;
	v(3) = getRandReal01() * 2.0f - 1.0f;
	v.normalize<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	rotOut.m_vec = v;
}
}   // namespace f4m_141891df0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141892090
// hkPseudoRandomGenerator::getRandomVectorRange   hkpseudorandomgenerator.cpp:74
namespace f4m_1418920a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 unknown000;
};

class hkPseudoRandomGenerator
{
public:
    void getRandomVector01(hkVector4f &result);
    void hkPseudoRandomGenerator_getRandomVectorRange(const hkVector4f &minimum, const hkVector4f &maximum, hkVector4f &result);
};

void hkPseudoRandomGenerator::hkPseudoRandomGenerator_getRandomVectorRange(const hkVector4f &minimum, const hkVector4f &maximum, hkVector4f &result)
{
    hkVector4f random;
    getRandomVector01(random);
    result.unknown000 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(maximum.unknown000, minimum.unknown000), random.unknown000), minimum.unknown000);
}
}   // namespace f4m_1418920a0

// @f4 0x1418920e0
// hkPseudoRandomGenerator::getRandomPointInTriangle   hkpseudorandomgenerator.cpp:81
namespace f4m_1418920f0 {
extern const __m128 DAT_143828480;

struct hkVector4f
{
    __m128 m_quad;
};

class hkPseudoRandomGenerator
{
public:
    float getRandReal01();
    void getRandomPointInTriangle(hkVector4f const& A, hkVector4f const& B, hkVector4f const& C, hkVector4f& vecOut);
};

// src: PC_PDB_2019 0x1418920f0
void hkPseudoRandomGenerator::getRandomPointInTriangle(hkVector4f const& A, hkVector4f const& B, hkVector4f const& C, hkVector4f& vecOut)
{
    float first = getRandReal01();
    __m128 u = _mm_shuffle_ps(_mm_load_ss(&first), _mm_load_ss(&first), 0);
    float second = getRandReal01();
    __m128 v = _mm_shuffle_ps(_mm_load_ss(&second), _mm_load_ss(&second), 0);
    __m128 one = DAT_143828480;
    __m128 mask = _mm_cmplt_ps(one, _mm_add_ps(v, u));
    u = _mm_or_ps(_mm_and_ps(_mm_sub_ps(one, u), mask), _mm_andnot_ps(mask, u));
    v = _mm_or_ps(_mm_and_ps(_mm_sub_ps(one, v), mask), _mm_andnot_ps(mask, v));
    __m128 w = _mm_sub_ps(_mm_sub_ps(one, u), v);
    __m128 result = _mm_mul_ps(A.m_quad, w);
    result = _mm_add_ps(result, _mm_mul_ps(B.m_quad, u));
    result = _mm_add_ps(result, _mm_mul_ps(C.m_quad, v));
    vecOut.m_quad = result;
}
}   // namespace f4m_1418920f0
