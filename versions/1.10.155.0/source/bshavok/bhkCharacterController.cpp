#include "bshavok/bhkcharactercontroller.h"
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bhkCharacterController::fCharControllerWarpDistSqr("fCharControllerWarpDistSqr:HAVOK", 6000000.0f);

namespace {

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
