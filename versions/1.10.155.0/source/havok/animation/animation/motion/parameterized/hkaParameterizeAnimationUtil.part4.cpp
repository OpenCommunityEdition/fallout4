#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x142014130
// hkaParameterizeAnimationUtil::projectPointOntoCircle   hkaparameterizeanimationutil.cpp:301
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_142014140 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaParameterizeAnimationUtil {
public:
    static void projectPointOntoCircle(const hkVector4f &pointIn, const hkVector4f &center, float radius, hkVector4f &pointOut);
};

// src: PC_PDB_2019 0x142014140
void hkaParameterizeAnimationUtil::projectPointOntoCircle(const hkVector4f &pointIn, const hkVector4f &center, float radius, hkVector4f &pointOut) {
    pointOut.setSub(pointIn, center);
    pointOut.normalize<3>();
    pointOut.mul(hkSimdFloat32::fromFloat(radius));
    pointOut.add(center);
}
}   // namespace f4m_142014140
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
