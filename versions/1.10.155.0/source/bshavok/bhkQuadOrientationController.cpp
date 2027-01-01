#include <xmmintrin.h>
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkquadorientationcontroller.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/math/vector/hkvector4f.h"

namespace {

SettingT<INISettingCollection> bUseCastFromOffset("bUseCastFromOffset:Havok", true);
BSFixedString StabilityFrontC("P-CCStabilityFront");
BSFixedString StabilityBackC("P-CCStabilityBack");
BSFixedString StabilityLeftC("P-CCStabilityLeft");
BSFixedString StabilityRightC("P-CCStabilityRight");

}  // namespace

bhkQuadOrientationController::~bhkQuadOrientationController() {}

bool bhkQuadOrientationController::IsContactPointTooHighImpl(bhkCharacterController &arCharCon, float afStepHeightAdjust, float afHitz,
    int aiClosestIdx, bool &arbStairMaterialOnly) {
    float fheightC = afHitz - SupportQueryPosA_WS[aiClosestIdx].m_quad.m128_f32[2] + arCharCon.QStepHeight();
    bool bResult = false;
    if (fheightC > 0.0f) {
        if (fheightC > afStepHeightAdjust)
            bResult = true;
        else
            arbStairMaterialOnly = true;
    }
    return bResult;
}

bool bhkQuadOrientationController::IsReleasableImpl() {
    return true;
}

void bhkQuadOrientationController::SetSizeImpl(bhkCharacterController &arCharacterController, float afValue) {}

void bhkQuadOrientationController::AdjustMovingBumpedObjectImpl(bhkCharacterController &arCharacterController,
                                                                const hkVector4f &arVector4f, float afValue, hkVector4f &arVector4f2) {}
