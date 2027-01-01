#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkquadorientationcontroller.h"
#include "bsmain/xinisetting.h"
#include "havok/common/base/math/vector/hkvector4f.h"

namespace {

SettingT<INISettingCollection> bUseCastFromOffset("bUseCastFromOffset:Havok", true);

}  // namespace

bhkQuadOrientationController::~bhkQuadOrientationController() {}

bool bhkQuadOrientationController::IsReleasableImpl() {
    return true;
}

void bhkQuadOrientationController::SetSizeImpl(bhkCharacterController &arCharacterController, float afValue) {}

void bhkQuadOrientationController::AdjustMovingBumpedObjectImpl(bhkCharacterController &arCharacterController,
                                                                const hkVector4f &arVector4f, float afValue, hkVector4f &arVector4f2) {}
