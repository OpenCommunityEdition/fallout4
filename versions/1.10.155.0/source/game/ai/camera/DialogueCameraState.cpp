#include <intrin.h>
#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/camera/tescamera.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/gameplay/bgscamerapath.h"
#include "shared/tesforms/gameplay/bgscamerapathmanager.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> bDialgoueCameraPlayShootCameras;
namespace { extern unsigned int iInputLayerID; }
extern BGSCameraPathManager *pCameraPathManager;
namespace { extern bool bDelayClearData; }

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

DialogueCameraState::DialogueCameraState(TESCamera &arCamera, unsigned int auiID) : ThirdPersonState(arCamera, auiID),
    fCameraTimer(0.0f), fCameraMinTimer(0.0f), pCameraList(0), pCamera(0), pImagespaceMod(0), fPlaybackTimer(0.0f),
    fNextSceneTimer(0.0f), pCameraPath(0), eDialogueCameraAction(0), eDialogueNewCameraAction(0), fDialoguePathMaxTime(0.0f),
    pForceCameraPath(0), uiShootActionsAvailable(0), uiShootActionsPlayed(0), CamRotation(NiPoint3::ZERO),
    CamTranslation(NiPoint3::ZERO), PlayerStartingPos(NiPoint3::ZERO), bPlayerControlsReenabled(false) {
    bool DVar = bDialgoueCameraPlayShootCameras.uValue.b;
    bChangedSpeakerAndListener = false;
    bEnteredFrom1stP = false;
    bAllow1stP = true;
    bPlayingEventCam = false;
    bPlayOpening = DVar;
}

DialogueCameraState::~DialogueCameraState() {
    ClearData();
    TESObjectREFR *primary = spDialoguePrimary;
    TESObjectREFR *listener = spDialogueListener;
    TESObjectREFR *speaker = spDialogueSpeaker;
    TESObjectREFR *target = spDialogueTarget;
    Actor *player = spDialoguePlayer;
    NiAVObject *animatedBone = spAnimatedBone;
}

bool DialogueCameraState::FindNewCameraList() {
    if (pForceCameraPath)
        pCameraPath = pForceCameraPath;
    else
        pCameraPath = pCameraPathManager->GetCameraPathToPlay(spDialoguePrimary, spDialogueTarget, fDialoguePathMaxTime);
    if (!pCameraPath && !pPlayer->Is3rdPersonVisible())
        PlayerCamera::QInstance().Force3rdPerson();
    if (pCameraPath)
        pCameraList = pCameraPath->GetShotList();
    else
        pCameraList = 0;
    return pCameraList != 0;
}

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

void DialogueCameraState::PlayEventCamera(BGSCameraShot *apCamera, TESObjectREFR *apLocationRef, TESObjectREFR *apTargetRef) {
    spDialogueEventCamRef = apLocationRef;
    spDialogueEventCamTargetRef = apTargetRef;
    if (pCamera)
        pCamera->FreeCamera();
    pCamera = apCamera;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    pCameraPath = 0;
    pCameraList = 0;
    eDialogueCameraAction = eDialogueNewCameraAction = apCamera->GetCameraAction();
    bChangedSpeakerAndListener = false;
}

void DialogueCameraState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    ThirdPersonState::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&iInputLayerID, 4, 0);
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
