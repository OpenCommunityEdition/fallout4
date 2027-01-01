#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" {
extern __declspec(align(16)) const int HK_MASKTOCMP_F[64];
}
#include "hkPlanarPrelude.h"

// @f4 0x1418a5d80
// hkaPoseMatchingUtility_RemoveTwist   hkaposematchingutility.cpp:22
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")
namespace f4m_1418a5d90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_f
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define g_vectorfConstants g_vectorfConstants_f


extern const char DAT_140000000;

// src: PC_PDB_2019 0x1418a5d90
void hkaPoseMatchingUtility_RemoveTwist(const hkVector4f &direction, hkQuaternionf &rotationInOut) {
    hkVector4f absDirection;
    absDirection.setAbs(direction);
    hkVector4f maxComponent;
    maxComponent.setHorizontalMax<3>(absDirection);
    hkVector4fComparison isMax = absDirection.greaterEqual(maxComponent);
    hkVector4fComparison xyzMask;
    xyzMask.set<hkVector4ComparisonMask::MASK_XYZ>();
    isMax.setAnd(isMax, xyzMask);

    const char* imageBase = &DAT_140000000;
    const int mask = isMax.getMask();
    const int axis = (1 << (int)((const unsigned char*)imageBase)[0x2dcab90 + mask]) & 3;
    hkVector4f proj = ((const hkVector4f*)(imageBase + 0x3828620))[axis];

    proj._setRotatedDir(rotationInOut, proj);
    hkRotationf r;
    hkVector4f z;
    z.setCross(proj, direction);
    z.normalize<3>();
    hkVector4f x;
    x.setCross(direction, z);
    r.setCols(x, direction, z);
    hkQuaternionf q(r), inverse;
    inverse.setInverse(q);
    rotationInOut.setMul(inverse, rotationInOut);
}
}   // namespace f4m_1418a5d90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")
