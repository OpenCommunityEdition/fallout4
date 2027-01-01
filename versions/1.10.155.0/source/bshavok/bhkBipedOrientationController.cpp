#include "bshavok/bhkbipedorientationcontroller.h"
#include "bshavok/bhkcharactercontroller.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

bhkBipedOrientationController::~bhkBipedOrientationController() {}

bool bhkBipedOrientationController::IsReleasableImpl() {
    return false;
}

void bhkBipedOrientationController::ResetSupportImpl() {}

void bhkBipedOrientationController::UpdateSupportQueryLocationsImpl(bhkCharacterController &arCharacterController) {}

void bhkBipedOrientationController::AddToClosestSupportImpl(const hkVector4f &arVector4f) {}

int bhkBipedOrientationController::AdjustCastBasedOnSupportImpl(bhkCharacterController &arCharacterController,
                                                                const hkVector4f &arVector4f, hkVector4f &arVector4f2) {
    return -1;
}

void bhkBipedOrientationController::ApplyRotationForBumpedCharacterImpl(bhkCharacterController &arCharacterController,
                                                                        const hkContactPoint &arContactPoint,
                                                                        bhkCharacterController &arCharacterController2) {}

bool bhkBipedOrientationController::IsContactPointTooHighImpl(bhkCharacterController &arCharacterController, float afValue, float afValue2,
                                                              int aiValue, bool &arValue) {
    return true;
}
