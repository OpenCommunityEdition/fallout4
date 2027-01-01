#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x141dded50
// hclCharacterUtils::_calculateWorldDelta   hclcharacterutils.cpp:187
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141dded60 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f

class hclCharacterUtils {
public:
    static void _calculateWorldDelta(const hkQsTransformf& worldFromOldModelTransform,
                                     const hkQsTransformf& worldFromNewModelTransform, hkQsTransformf& worldDeltaOut);
};

// src: PC_PDB_2019 0x141dded60
void hclCharacterUtils::_calculateWorldDelta(const hkQsTransformf& worldFromOldModelTransform,
                                             const hkQsTransformf& worldFromNewModelTransform,
                                             hkQsTransformf& worldDeltaOut) {
    hkQsTransformf oldModelFromWorld;
    oldModelFromWorld.setInverse(worldFromOldModelTransform);
    worldDeltaOut.setMul(worldFromNewModelTransform, oldModelFromWorld);
}
}   // namespace f4m_141dded60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
