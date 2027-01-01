#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharactercontroller.local.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

bool bhkCharacterControllerShapeManager::CapsuleKey::operator==(const bhkCharacterControllerShapeManager::CapsuleKey &other) {
    return VertA.x == other.VertA.x && VertA.y == other.VertA.y && VertA.z == other.VertA.z && VertB.x == other.VertB.x &&
        VertB.y == other.VertB.y && VertB.z == other.VertB.z && fRadius == other.fRadius;
}

SettingT<INISettingCollection> bhkCharacterController::fCharControllerWarpDistSqr("fCharControllerWarpDistSqr:HAVOK", 6000000.0f);

namespace {

bhkNPCollisionObject *FindCharacterWorldObjFunctor::QBumper() const {
    return spBumper;
}

SettingT<INISettingCollection> bAllowCharacterBumper("bAllowCharacterBumper:HAVOK", true);

}  // namespace

SettingT<INISettingCollection> bhkCharacterController::bUseCharacterRBS("bUseCharacterRB:HAVOK", true);

void bhkCharacterController::SetRadius(float afValue) {}

void bhkCharacterController::ChangeSize(float afValue) {}

namespace {

SettingT<INISettingCollection> fGoodPosCheckDepthS("fGoodPosCheckDepth:HAVOK", 0.1f);
SettingT<INISettingCollection> fGoodPosCastCheckDepthS("fGoodPosCastCheckDepth:HAVOK", 0.1f);
SettingT<INISettingCollection> fStepHeightModifier("fStepHeightModifier:HAVOK", 0.5f);

}  // namespace

void bhkCharacterController::ClearCollectorData() {
    ClearCollectorDataImpl();
}
