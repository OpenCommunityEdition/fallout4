#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/camera/furniturecamerastate.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> fFurnitureCameraAngle_G;
extern SettingT<INISettingCollection> fFurnitureCameraZoom_G;
extern SettingT<INISettingCollection> fWorkbenchCameraPitch_G;
extern SettingT<INISettingCollection> fWorkbenchCameraTranslateX_G;
extern SettingT<INISettingCollection> fWorkbenchCameraTranslateY_G;
extern SettingT<INISettingCollection> fWorkbenchCameraTranslateZ_G;
extern SettingT<INISettingCollection> fWorkbenchCameraYaw_G;
extern SettingT<INISettingCollection> fWorkbenchCameraZoom_G;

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

void FurnitureCameraState::SetFurniture(const TESObjectREFR *apFurniture) {
    if (apFurniture && const_cast<TESObjectREFR *>(apFurniture)->IsFurniture()) {
        TESFurniture *pfurniture = static_cast<TESFurniture *>(apFurniture->GetObjectReference());
        if (pfurniture && pfurniture->IsWorkbench(apFurniture)) {
            fZoom = fWorkbenchCameraZoom_G.uValue.f;
            fPitch = fWorkbenchCameraPitch_G.uValue.f;
            fYaw = fWorkbenchCameraYaw_G.uValue.f;
            FocusTranslate = NiPoint3(fWorkbenchCameraTranslateX_G.uValue.f, fWorkbenchCameraTranslateY_G.uValue.f,
                fWorkbenchCameraTranslateZ_G.uValue.f);
            bUseCurrentHeading = true;
            return;
        }
    }
    fZoom = fFurnitureCameraZoom_G.uValue.f;
    fPitch = fFurnitureCameraAngle_G.uValue.f;
    fYaw = 0.0f;
    FocusTranslate = NiPoint3::ZERO;
    bUseCurrentHeading = false;
}
