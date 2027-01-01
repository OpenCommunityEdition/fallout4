#include <intrin.h>
#include "bscore/bscoremath.h"
#include "bscore/bstimer.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/camera/horsecamerastate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fHorseMaxUpwardPitch;
extern SettingT<INISettingCollection> fFreeRotationSpeed_G;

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

void HorseCameraState::Begin() {
    ThirdPersonState::Begin();
    NiPointer<Actor> pointer;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMount, pointer);
    Actor *horse = pointer;
    fLastHorseHeading = horse ? horse->GetHeading() : 0.0f;
}

void HorseCameraState::End() {
    ThirdPersonState::End();
    bAtMaxHorseAngle = false;
}

bool HorseCameraState::GetFreeRotationMode() const {
    return bFreeRotationEnabled || PlayerControls::QInstance().QTogglePOV();
}

void HorseCameraState::SetFreeRotationMode(bool abValue, bool abValue2) {}

void HorseCameraState::HandleLookInput(const NiPoint2 &arInput) {
    NiPointer<Actor> spTarget;
    if (reinterpret_cast<PlayerCamera *>(&rCamera)->GetCameraTarget(spTarget)) {
        NiPoint2 kScaled = arInput;
        NiPoint2 kInput = kScaled *= fFreeRotationSpeed_G.uValue.f;
        float flooking = appTimer.QRealTimeDeltaSeconds();
        NiPoint2 kResult;
        kResult.x = kInput.x * flooking;
        kResult.y = kInput.y * flooking;
        FreeRotation += kResult;
        FreeRotation.y = -spTarget->GetLooking();
        float fMaxPitch = DEG_TO_RAD * fHorseMaxUpwardPitch.uValue.f;
        if (FreeRotation.y > fMaxPitch) {
            FreeRotation.y = fMaxPitch;
        } else if (FreeRotation.y < -1.5707964f)
            FreeRotation.y = -1.5707964f;
        if (FreeRotation.y < 0.0f)
            fPitchZoomOffset = FreeRotation.y * -0.63661975f * 100.0f;
    }
}

void HorseCameraState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    ThirdPersonState::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&bAtMaxHorseAngle, sizeof(bAtMaxHorseAngle), 0);
    apSaveGameBuffer->SaveFormID(hMount, 0);
    apSaveGameBuffer->SaveData(&fLastHorseHeading, sizeof(fLastHorseHeading), 0);
}

void HorseCameraState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ThirdPersonState::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&bAtMaxHorseAngle, 1);
    apLoadGameBuffer->LoadFormID(hMount);
    apLoadGameBuffer->LoadData(&fLastHorseHeading, 4);
    NiPointer<Actor> sprider;
    bool b = BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMount, sprider);
    Actor *horse = sprider;
    if (b)
        PlayerCamera::QInstance().SetCameraTarget(horse);
}

void HorseCameraState::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    ThirdPersonState::Revert(apLoadGameBuffer);
    bAtMaxHorseAngle = false;
    hMount = BSUntypedPointerHandle<21, 5>::hNull;
    fLastHorseHeading = 0.0f;
}
