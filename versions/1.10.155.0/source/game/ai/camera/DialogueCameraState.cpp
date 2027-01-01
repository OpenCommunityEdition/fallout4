#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { extern bool bDelayClearData; }
extern SettingT<INISettingCollection> bDialgoueCameraPlayShootCameras;
namespace { extern unsigned int iInputLayerID; }

SettingT<INISettingCollection> fDialogueCameraNextSceneDelay("fDialogueCameraNextSceneDelay:Dialogue", 0.75f);
SettingT<INISettingCollection> fDialogueCameraCutVoiceLength("fDialogueCameraCutVoiceLength:Dialogue", 1.2f);
SettingT<INISettingCollection> fDialogueCameraSkipShortLineCameraTimer("fDialogueCameraSkipShortLineCameraTimer:Dialogue", 7.0f);
SettingT<INISettingCollection> bDialogueCameraSkipShortLineResetTimer("bDialogueCameraSkipShortLineResetTimer:Dialogue", false);
SettingT<INISettingCollection> bDialogueCameraSkipNPCtoNPCCamera("bDialogueCameraSkipNPCtoNPCCamera:Dialogue", false);
SettingT<INISettingCollection> fDialogueCameraLeftThumbstickExit("fDialogueCameraLeftThumbstickExit:Dialogue", 0.5f);
SettingT<INISettingCollection> fDialogueCameraPlayerPosDeltaExit("fDialogueCameraPlayerPosDeltaExit:Dialogue", 60.0f);
SettingT<INISettingCollection> fDialogueCameraMouseMoveExit("fDialogueCameraMouseMoveExit:Dialogue", 80.0f);
SettingT<INISettingCollection> fDialogueCameraPlayerRotDeltaExit("fDialogueCameraPlayerRotDeltaExit:Dialogue", 8.0f);
SettingT<INISettingCollection> fDialogueCameraPlayerControlsDelay("fDialogueCameraPlayerControlsDelay:Dialogue", 0.13333334f);
SettingT<INISettingCollection> fDialogueCameraPlayerControlsTimer("fDialogueCameraPlayerControlsTimer:Dialogue", 0.6f);
SettingT<INISettingCollection> fDialogueCameraPlayerControlsRightStickTimer("fDialogueCameraPlayerControlsRightStickTimer:Dialogue", 1.5f);
SettingT<INISettingCollection> fDialogueCameraOffscreenBorder("fDialogueCameraOffscreenBorder:Dialogue", 0.1f);
SettingT<INISettingCollection> fDialogueCameraOffscreenSpring("fDialogueCameraOffscreenSpring:Dialogue", 1.0f);
SettingT<INISettingCollection> fDialogueCameraPlayerTooCloseDist("fDialogueCameraPlayerTooCloseDist:Dialogue", 65.0f);
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist("fDialogueCameraPlayerDesiredDist:Dialogue", 80.0f);
SettingT<INISettingCollection> bDialogueCameraPlayerTooClose2ndWay("bDialogueCameraPlayerTooClose2ndWay:Dialogue", true);
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist2ndWay("fDialogueCameraPlayerDesiredDist2ndWay:Dialogue", 50.0f);
SettingT<INISettingCollection> fDialogueCameraPlayerForceResponseDelay("fDialogueCameraPlayerForceResponseDelay:Dialogue", 1.0f);
SettingT<INISettingCollection> bDialgoueCameraPlayShootCameras("bDialogueCaemraPlayerShootCameras:Dialogue", false);
SettingT<INISettingCollection> fDialogueCameraPlayerRotBlendOutTime("fDialogueCameraPlayerRotBlendOutTime:Dialogue", 70.0f);

void DialogueCameraState::UpdateNumCameraShootActions() {
    uiShootActionsAvailable = 0;
    for (BSSimpleList<BGSCameraShot *> *pCameraList2 = pCameraList; pCameraList2; pCameraList2 = pCameraList2->GetNext()) {
        if (!pCameraList2->GetNext() && !pCameraList2->GetItem())
            return;
        if (pCameraList2->GetItem()->GetCameraAction() == BGSCameraShot::CA_SHOOT)
            ++uiShootActionsAvailable;
    }
}

void DialogueCameraState::ClearCurrentCamera(bool abAlsoClearPath) {
    if (pCamera)
        pCamera->FreeCamera();
    pCamera = 0;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    if (abAlsoClearPath) {
        pCameraPath = 0;
        pCameraList = 0;
    }
}

void DialogueCameraState::CheckClearData() {
    if (bDelayClearData) {
        ClearData();
        bDelayClearData = false;
    }
}

void DialogueCameraState::GetTranslation(NiPoint3 &arTranslation) const {
    arTranslation = CamTranslation;
}

void DialogueCameraState::SetCameraRotation(float afXRot, float afYRot, float afZRot) {
    CamRotation.x = afXRot;
    CamRotation.y = afYRot;
    CamRotation.z = afZRot;
}

void DialogueCameraState::SetCameraTranslation(const NiPoint3 &arTranslation) {
    CamTranslation = arTranslation;
}

void DialogueCameraState::SetCameraTarget(const NiPointer<TESObjectREFR> &arpTarget) {
    spDialogueTarget = arpTarget;
}

void DialogueCameraState::SetSpeaker(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,
                                     HandleManager> > &arpSpeaker) {
    spDialogueSpeaker = &*arpSpeaker;
}

void DialogueCameraState::SetListener(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,
                                      HandleManager> > &arpListener) {
    spDialogueListener = &*arpListener;
}

void DialogueCameraState::SetPrimary(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,
                                     HandleManager> > &arpPrimary) {
    spDialoguePrimary = &*arpPrimary;
}

void DialogueCameraState::SetPlayOpening(bool abPlayOpening) {
    if (bDialgoueCameraPlayShootCameras.Bool())
        bPlayOpening = abPlayOpening;
}

void DialogueCameraState::SetEnteredFrom1stP(bool abEnteredFrom1stP) {
    bEnteredFrom1stP = abEnteredFrom1stP;
}

void DialogueCameraState::SetAllow1stP(bool abAllow1stP) {
    bAllow1stP = abAllow1stP;
}

void DialogueCameraState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ThirdPersonState::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->GetVersion() >= 38)
        apLoadGameBuffer->LoadDataEndian(&iInputLayerID, 4, 4);
}

void DialogueCameraState::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    ThirdPersonState::Revert(apLoadGameBuffer);
    ClearData();
}
