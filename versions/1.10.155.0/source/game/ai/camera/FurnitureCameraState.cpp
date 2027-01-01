#include "bsmain/xinisetting.h"
#include "game/ai/camera/furniturecamerastate.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

SettingT<INISettingCollection> fFurnitureCameraZoom_G("fFurnitureCameraZoom:Camera", 250.0f);
SettingT<INISettingCollection> fFurnitureCameraAngle_G("fFurnitureCameraAngle:Camera", 0.3926991f);
SettingT<INISettingCollection> fWorkbenchCameraZoom_G("fWorkbenchCameraZoom:Camera", 100.0f);
SettingT<INISettingCollection> fWorkbenchCameraPitch_G("fWorkbenchCameraPitch:Camera", 0.5f);
SettingT<INISettingCollection> fWorkbenchCameraYaw_G("fWorkbenchCameraYaw:Camera", -1.0f);
SettingT<INISettingCollection> fWorkbenchCameraTranslateX_G("fWorkbenchCameraTranslateX:Camera", 0.0f);
SettingT<INISettingCollection> fWorkbenchCameraTranslateY_G("fWorkbenchCameraTranslateY:Camera", 50.0f);
SettingT<INISettingCollection> fWorkbenchCameraTranslateZ_G("fWorkbenchCameraTranslateZ:Camera", -50.0f);

void FurnitureCameraState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    ThirdPersonState::SaveGame(apSaveGameBuffer);
}

void FurnitureCameraState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ThirdPersonState::LoadGame(apLoadGameBuffer);
}

void FurnitureCameraState::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    ThirdPersonState::Revert(apLoadGameBuffer);
}

void FurnitureCameraState::GetTranslation(NiPoint3 &arTranslation) const {
    NiQuaternion kQuaternion;
    GetRotation(kQuaternion);
    NiMatrix3 kMatrix3;
    kQuaternion.ToRotation(kMatrix3);
    GetTranslation(arTranslation, kMatrix3);
}
