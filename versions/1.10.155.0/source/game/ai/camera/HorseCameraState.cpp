#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/camera/horsecamerastate.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/ai/movement/playercontrols.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/camera/tescamera.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> fOverShoulderHorsePosX_G("fOverShoulderHorsePosX:Camera", 0.0f);
SettingT<INISettingCollection> fOverShoulderHorsePosZ_G("fOverShoulderHorsePosZ:Camera", 0.0f);
SettingT<INISettingCollection> fOverShoulderHorseAddY_G("fOverShoulderHorseAddY:Camera", -300.0f);
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosX_G("fOverShoulderRangedMountedPosX", 0.0f);
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosZ_G("fOverShoulderRangedMountedPosZ", 90.0f);
SettingT<GameSettingCollection> fOverShoulderRangedMountedAddY_G("fOverShoulderRangedMountedAddY", -150.0f);
SettingT<INISettingCollection> fHorseMaxAngleBeforeTurn_G("fHorseMaxAngleBeforeTurn:Camera", 90.0f);
SettingT<GameSettingCollection> fHorseMaxUpwardPitch("fHorseMaxUpwardPitch", 25.0f);

HorseCameraState::HorseCameraState(TESCamera &arCamera, unsigned int auiID) : ThirdPersonState(arCamera, auiID),
                                   hMount(BSUntypedPointerHandle<21, 5>::hNull), fLastHorseHeading(0.0f), bAtMaxHorseAngle(false) {}

void HorseCameraState::SetMount(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahMount) {
    hMount = ahMount;
}

void HorseCameraState::End() {
    ThirdPersonState::End();
    bAtMaxHorseAngle = false;
}

bool HorseCameraState::GetFreeRotationMode() const {
    return bFreeRotationEnabled || PlayerControls::QInstance().QTogglePOV();
}

void HorseCameraState::SetFreeRotationMode(bool abValue, bool abValue2) {}

void HorseCameraState::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    ThirdPersonState::Revert(apLoadGameBuffer);
    bAtMaxHorseAngle = false;
    hMount = BSUntypedPointerHandle<21, 5>::hNull;
    fLastHorseHeading = 0.0f;
}
