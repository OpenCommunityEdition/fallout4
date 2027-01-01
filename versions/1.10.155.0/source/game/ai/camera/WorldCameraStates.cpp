#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/camera/worldcamerastates.h"
#include "shared/camera/tescamerastate.h"

#undef BS_FILE
#define BS_FILE "AI\\Camera\\WorldCameraStates.cpp"

SettingT<INISettingCollection> fWorldTransitionSpeed_G("fWorldTransitionSpeed:Camera", 0.75f);

SettingT<INISettingCollection> fWorldMinPanSpeed_G("fWorldMinPanSpeed:Camera", 6e+04f);

SettingT<INISettingCollection> fWorldMaxPanSpeed_G("fWorldMaxPanSpeed:Camera", 7.5e+04f);

SettingT<INISettingCollection> fWorldZoomSpeed_G("fWorldZoomSpeed:Camera", 2.0f);

SettingT<INISettingCollection> fWorldMinHeight_G("fWorldMinHeight:Camera", 5e+04f);

SettingT<INISettingCollection> fWorldMaxHeight_G("fWorldMaxHeight:Camera", 8e+04f);

SettingT<INISettingCollection> fWorldInitialPitch_G("fWorldInitialPitch:Camera", 5e+01f);

SettingT<INISettingCollection> fWorldMinPitch_G("fWorldMinPitch:Camera", 15.0f);

SettingT<INISettingCollection> fWorldMaxPitch_G("fWorldMaxPitch:Camera", 75.0f);

SettingT<INISettingCollection> fWorldYawRange_G("fWorldYawRange:Camera", 8e+01f);

SettingT<INISettingCollection> fWorldHeightAdjustmentForce_G("fWorldHeightAdjustmentForce:Camera", 4.0f);

namespace WorldCameraStates {

void Exit::Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) {
    AutoMemContext memContext(MC_UI_SYSTEM, true, BS_FILE, 421);
}

void Transition::Begin() {
    TransitionState::Begin();
    bTransitionDone = false;
}

}  // namespace WorldCameraStates
