#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x141f765e0
// BSTweenerModifier::InterpolateRotation   bstweenermodifier.cpp:152
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f765f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class BSTweenerModifier {
protected:
    void InterpolateRotation(const hkQuaternionf& q0, const hkQuaternionf& q1, float t, hkQuaternionf& result);
};

// src: PC_PDB_2019 0x141f765f0
void BSTweenerModifier::InterpolateRotation(const hkQuaternionf& q0, const hkQuaternionf& q1, float t, hkQuaternionf& result)
{
    float sign = 1.0f;
    if (!(q1.m_vec.dot<4>(q0.m_vec).getReal() >= 0.0f))
        sign = -1.0f;
    hkVector4f r;
    r.setMul(hkSimdFloat32(sign * t), q1.m_vec);
    r.addMul(hkSimdFloat32(1.0f - t), q0.m_vec);
    r.normalize<4>();
    result.m_vec.set(r(0), r(1), r(2), r(3));
}
}   // namespace f4m_141f765f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
