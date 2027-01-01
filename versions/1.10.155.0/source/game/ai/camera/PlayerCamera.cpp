#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderutil.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "game/ai/camera/firstpersonstate.h"
#include "game/ai/camera/ironsightsstate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "game/ai/camera/vatscamerastate.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/misc/main.h"
#include "game/misc/scenegraph.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/gameplay/bgscamerashot.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> fDefaultEyeHeightSC;
extern BSPointerHandle<Actor> hPlayer;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;
extern SettingT<INISettingCollection> bForceAutoVanityMode_G;
namespace { bool ShouldAdjust1stPersonFOVOnly(const PlayerCamera &arCamera); }
namespace CameraCaster { unsigned int GetCollisionGroup(); }

SettingT<INISettingCollection> bDisableAutoVanityMode_G("bDisableAutoVanityMode:Camera", false);
SettingT<INISettingCollection> bForceAutoVanityMode_G("bForceAutoVanityMode:Camera", false);
SettingT<INISettingCollection> fCameraCasterSize_G("fCameraCasterSize:Camera", 15.0f);
SettingT<INISettingCollection> fCameraCasterTargetPASize_G("fCameraCasterTargetPASize:Camera", 15.0f);
SettingT<INISettingCollection> fCameraCasterTargetFurnitureSize_G("fCameraCasterTargetFurnitureSize:Camera", 40.0f);
SettingT<INISettingCollection> fCameraCasterTargetSize_G("fCameraCasterTargetSize:Camera", 8.0f);
SettingT<INISettingCollection> fCameraCasterBleedOutSize_G("fCameraCasterBleedOutSize:Camera", 17.0f);
SettingT<INISettingCollection> fCameraCasterDialogueSize_G("fCameraCasterDialogueSize:Camera", 3.0f);
SettingT<INISettingCollection> fCharControllerCheckHeightOffset_G("fCharControllerCheckHeightOffset:Camera", 124.0f);
SettingT<INISettingCollection> fLookingSpeed_G("fLookingSpeed:Camera", 0.1f);
SettingT<INISettingCollection> fMinTimeInvisible_G("fMinTimeInvisible:Camera", 0.05f);
SettingT<INISettingCollection> iHorseTransitionMillis_G("iHorseTransitionMillis:Camera", 500);
SettingT<INISettingCollection> iBleedoutTransitionMillis_G("iBleedoutTransitionMillis:Camera", 500);
SettingT<INISettingCollection> iAnimatedTransitionMillis_G("iAnimatedTransitionMillis:Camera", 1000);
SettingT<INISettingCollection> iDialogueTransitionMillis_G("iDialogueTransitionMillis:Camera", 500);
SettingT<INISettingCollection> fHorseDismountYawCorrection("fHorseDismountYawCorrection:Camera", 0.32f);
SettingT<INISettingCollection> fPitchZeroBlendTime_G("fPitchZeroBlendTime:Camera", 0.75f);
SettingT<INISettingCollection> fDefaultEyeHeightSC("fDefaultEyeHeight:Camera", 120.0f);

TESCameraState *PlayerCamera::QCameraState(unsigned int auiState) {
    return CameraStatesA[auiState].GetPtr();
}

const TESCameraState *PlayerCamera::QCameraState(unsigned int auiState) const {
    return CameraStatesA[auiState].GetPtr();
}

bool PlayerCamera::QCameraEquals(unsigned int auiState) const {
    return spCurrentState.GetPtr() && spCurrentState == CameraStatesA[auiState].GetPtr();
}

ThirdPersonState *PlayerCamera::QThirdPersonCameraState(unsigned int auiState) {
    return static_cast<ThirdPersonState *>(CameraStatesA[auiState].GetPtr());
}

const ThirdPersonState *PlayerCamera::QThirdPersonCameraState(unsigned int auiState) const {
    return static_cast<const ThirdPersonState *>(CameraStatesA[auiState].GetPtr());
}

void PlayerCamera::Init1stPersonCamera3D(NiAVObject &ar3DRoot, NiAVObject *apCamera3D) {
    static_cast<FirstPersonState *>(CameraStatesA[0].GetPtr())->Init3D(ar3DRoot, apCamera3D);
    if (apCamera3D)
        static_cast<IronSightsState *>(CameraStatesA[4].GetPtr())->SetCameraObject(apCamera3D);
}

void PlayerCamera::Clear1stPersonCamera3D() {
    if (CameraStatesA[0].GetPtr())
        static_cast<FirstPersonState *>(CameraStatesA[0].GetPtr())->Clear3D();
}

void PlayerCamera::Init3rdPersonCamera3D(NiAVObject &ar3DRoot) {
    for (int i = 0; i < 5; ++i)
        static_cast<ThirdPersonState *>(CameraStatesA[i + 8].GetPtr())->Init3D(ar3DRoot);
    static_cast<ThirdPersonState *>(CameraStatesA[7].GetPtr())->Init3D(ar3DRoot);
}

void PlayerCamera::UpdateFreeCamera() {
    TESCamera::Update();
}

BSEventNotifyControl PlayerCamera::ProcessEvent(const UserEventEnabledEvent &arEvent, BSTEventSource<UserEventEnabledEvent> *) {
    if (!(static_cast<unsigned char>(arEvent.QOldUserEventFlag()) & 0x20))
        return Continue;
    if (static_cast<unsigned char>(arEvent.QUserEventFlag()) & 0x20)
        return Continue;
    PlayerCamera::QInstance().StopAutoVanityMode();
    return Continue;
}

void PlayerCamera::Set1stPerson() {
    if (pPlayer->IsOnMount()) {
        if (hCameraTarget == pPlayer->GetMountHandle())
            hCameraTarget = hPlayer;
    }
    if (hCameraTarget == hPlayer) {
        TESCameraState *pCameraState = spCurrentState.GetPtr();
        if (!pCameraState || spCurrentState != CameraStatesA[0].GetPtr()) {
            if (PlayerControls::QInstance().QAllowChangePOV()) {
                if (!pPlayer->TryDialogueCamera(true, false))
                    SetState(CameraStatesA[0].GetPtr());
            }
        }
    }
}

void PlayerCamera::Force1stPerson() {
    if (pPlayer->IsOnMount()) {
        if (hCameraTarget == pPlayer->GetMountHandle())
            hCameraTarget = hPlayer;
    }
    if (hCameraTarget == hPlayer) {
        TESCameraState *current = spCurrentState.GetPtr();
        if ((!current || spCurrentState != CameraStatesA[0].GetPtr()) && !pPlayer->TryDialogueCamera(true, false))
            SetState(CameraStatesA[0].GetPtr());
    }
}

void PlayerCamera::Get3rdPersonShoulderOffset(NiPoint3 &arOffset, bool abIgnoreY) {
    if (CameraStatesA[8].GetPtr()) {
        static_cast<ThirdPersonState *>(CameraStatesA[8].GetPtr())->GetShoulderOffset(arOffset, abIgnoreY);
        return;
    }
    arOffset = NiPoint3::ZERO;
}

void PlayerCamera::Get3rdPersonRootOffset(NiPoint3 &arOffset) {
    if (CameraStatesA[8].GetPtr()) {
        static_cast<ThirdPersonState *>(CameraStatesA[8].GetPtr())->GetRootOffset(arOffset);
        return;
    }
    arOffset = NiPoint3::ZERO;
}

bool PlayerCamera::IsCameraDrivingLooking() const {
    TESCameraState *pCameraState = spCurrentState.GetPtr();
    TESCameraState *other = CameraStatesA[0].GetPtr();
    return (pCameraState && spCurrentState == other && static_cast<FirstPersonState *>(other)->QCameraOverride()) || bZeroOutPitch;
}

void PlayerCamera::StartAutoVanityMode() {
    if (spCurrentState.GetPtr() && spCurrentState == CameraStatesA[1].GetPtr())
        return;
    if (!PlayerControls::QInstance().QAllowChangePOV())
        return;
    if (pPlayer->IsOnMount())
        hCameraTarget = pPlayer->GetMountHandle();
    PushState(CS_AUTOVANITY);
}

void PlayerCamera::StopAutoVanityMode() {
    TESCameraState *pstate = spCurrentState.GetPtr();
    if (!(pstate && spCurrentState == CameraStatesA[1].GetPtr()))
        return;
    if (pPlayer->IsOnMount()) {
        BSPointerHandle<Actor> *pPointerHandle = &pPlayer->GetMountHandle();
        if (hCameraTarget == *pPointerHandle)
            hCameraTarget = hPlayer;
    }
    ReturnToLastTempState();
}

void PlayerCamera::SetAllowAutoVanityMode(bool abFlag) {
    if (abFlag) {
        if (!bDisableAutoVanityMode_G.uValue.b) {
            bAllowAutoVanityMode = true;
            return;
        }
    }
    bAllowAutoVanityMode = false;
}

void PlayerCamera::ForceAutoVanityMode() {
    bForceAutoVanityMode_G = !bDisableAutoVanityMode_G.uValue.b;
}

void PlayerCamera::StartPlayerDeathCamera() {
    if (hCameraTarget == hPlayer) {
        if (!IsInVATSState()) {
            pPlayer->StopDialogueCamera(false, false);
            StartVATSMode();
        }
    }
}

void PlayerCamera::StartVATSMode() {
    if (hCameraTarget != hPlayer)
        return;
    if (IsInVATSState())
        return;
    TESCameraState *pstate = spCurrentState.GetPtr();
    NiPoint3 currentCameraPos;
    pstate->GetTranslation(currentCameraPos);
    TESCameraState *current = spCurrentState.GetPtr();
    if (current && current == CameraStatesA[12].GetPtr())
        static_cast<DialogueCameraState *>(CameraStatesA[12].GetPtr())->SetCameraTranslation(currentCameraPos);
    else
        static_cast<VATSCameraState *>(CameraStatesA[2].GetPtr())->SetCameraTranslation(currentCameraPos);
    TESCameraState *pCameraState = CameraStatesA[2].GetPtr();
    current = spCurrentState.GetPtr();
    if (current && current == CameraStatesA[6].GetPtr()) {
        TempReturnStatesA.Add(pCameraState);
        return;
    }
    TempReturnStatesA.Add(spCurrentState);
    SetState(pCameraState);
}

void PlayerCamera::ForceVATSMode() {
    if (hCameraTarget == hPlayer) {
        if (!IsInVATSState())
            SetState(CameraStatesA[2].GetPtr());
    }
}

void PlayerCamera::StopVATSMode() {
    ReturnToLastTempState();
    TESCameraState *pstate = spCurrentState.GetPtr();
    float transition = pstate
        && spCurrentState == CameraStatesA[0].GetPtr() ? BSSceneGraph::fDefault1stPersonFOV.uValue.f : BSSceneGraph::fDefaultWorldFOV.uValue.f;
    BSShaderUtil::SetCameraFOV(Main::GetWorldSceneGraph(), transition, true, 0, false);
}

void PlayerCamera::SetSpecialCameraPosition(const NiPoint3 &arNewPosition) {
    if (spCurrentState.GetPtr()) {
        TESCameraState *pCameraState = CameraStatesA[12].GetPtr();
        if (spCurrentState == pCameraState) {
            static_cast<DialogueCameraState *>(pCameraState)->SetCameraTranslation(arNewPosition);
            return;
        }
        static_cast<VATSCameraState *>(CameraStatesA[2].GetPtr())->SetCameraTranslation(arNewPosition);
        return;
    }
    static_cast<VATSCameraState *>(CameraStatesA[2].GetPtr())->SetCameraTranslation(arNewPosition);
}

bool PlayerCamera::GetDialogueCameraEnteredFrom1stP() {
    bool benteredFrom1st = false;
    DialogueCameraState *pstate = static_cast<DialogueCameraState *>(CameraStatesA[12].GetPtr());
    if (pstate && pstate->QEnteredFrom1stP())
        benteredFrom1st = true;
    return benteredFrom1st;
}

bool PlayerCamera::GetDialogueCameraAllow1stP() {
    DialogueCameraState *pstate = static_cast<DialogueCameraState *>(CameraStatesA[12].GetPtr());
    bool ballow1stP = false;
    if (pstate && pstate->QAllow1stP())
        ballow1stP = true;
    return ballow1stP;
}

void PlayerCamera::SetDialogueCameraAllow1stP(bool abAllow1stP) {
    if (CameraStatesA[12].GetPtr())
        static_cast<DialogueCameraState *>(CameraStatesA[12].GetPtr())->SetAllow1stP(abAllow1stP);
}

bool PlayerCamera::GetDialogueCameraTryEventCam() {
    TESCameraState *sub_ptr = CameraStatesA[12].GetPtr();
    bool btryEventCam = false;
    if (sub_ptr) {
        DialogueCameraState *pstate = static_cast<DialogueCameraState *>(sub_ptr);
        if (pstate->QEventCamRef())
            btryEventCam = true;
    }
    return btryEventCam;
}

void PlayerCamera::PlayDialogueCameraEventCam(BSSimpleList<BGSCameraShot *> *apCameraList, TESObjectREFR *apLocationRef,
    TESObjectREFR *apTargetRef) {
    if (apLocationRef) {
        if (apTargetRef) {
            if (apCameraList) {
                DialogueCameraState *pstate = static_cast<DialogueCameraState *>(CameraStatesA[12].GetPtr());
                if (pstate)
                    pstate->PlayEventCamera(apCameraList, apLocationRef, apTargetRef);
            }
        }
    }
}

void PlayerCamera::PlayDialogueCameraEventCam(BGSCameraShot *apCamera, TESObjectREFR *apLocationRef, TESObjectREFR *apTargetRef) {
    if (apLocationRef && apTargetRef && apCamera) {
        DialogueCameraState *pstate = static_cast<DialogueCameraState *>(CameraStatesA[12].GetPtr());
        if (pstate)
            pstate->PlayEventCamera(apCamera, apLocationRef, apTargetRef);
    }
}

void PlayerCamera::UpdateTrailerCameraMode() {
    if (bTrailerCameraMode)
        CameraStatesA[3]->Update(CameraStatesA[3]);
}

unsigned int PlayerCamera::GetCameraCasterCollisionGroup() const {
    return CameraCaster::GetCollisionGroup();
}

void PlayerCamera::Get1stPersonCameraPosition(NiPoint3 &arPosition) {
    TESCameraState *pCameraState = CameraStatesA[0].GetPtr();
    if (pCameraState) {
        pCameraState->GetTranslation(arPosition);
        return;
    }
    arPosition = NiPoint3::ZERO;
}

void PlayerCamera::Get1stPersonGeometryOffset(NiPoint3 &arOffset) const {
    FirstPersonState *pstate = static_cast<FirstPersonState *>(CameraStatesA[0].GetPtr());
    if (pstate) {
        pstate->GetGeometryOffset(arOffset);
        return;
    }
    arOffset = NiPoint3::ZERO;
}

float PlayerCamera::Get3rdPersonCameraEyeHeight() {
    if (CameraStatesA[8].GetPtr()) {
        NiAVObject *scale = static_cast<ThirdPersonState *>(CameraStatesA[8].GetPtr())->QCameraNode();
        if (scale)
            return pPlayer->GetScale() * scale->GetLocalTransform().m_Translate.z;
    }
    return fDefaultEyeHeightSC.uValue.f;
}

void PlayerCamera::StartIronSightsMode() {
    if (hCameraTarget == hPlayer) {
        TESCameraState *pstate = spCurrentState.GetPtr();
        if (!pstate || spCurrentState != CameraStatesA[4].GetPtr()) {
            TESCameraState *pCameraState = CameraStatesA[4].GetPtr();
            if (pstate) {
                if (spCurrentState == CameraStatesA[6].GetPtr()) {
                    TempReturnStatesA.Add(pCameraState);
                    return;
                }
            }
            TempReturnStatesA.Add(spCurrentState);
            SetState(pCameraState);
        }
    }
}

void PlayerCamera::StopIronSightsMode() {
    if (spCurrentState.GetPtr()) {
        if (spCurrentState == CameraStatesA[4].GetPtr())
            ReturnToLastTempState();
    }
}

void PlayerCamera::StartTempForced3rdPerson() {
    TESCameraState *pstate = spCurrentState.GetPtr();
    TESCameraState *pCameraState = CameraStatesA[8].GetPtr();
    if (pstate) {
        if (spCurrentState == CameraStatesA[6].GetPtr()) {
            TempReturnStatesA.Add(pCameraState);
            return;
        }
        TempReturnStatesA.Add(spCurrentState);
        SetState(pCameraState);
        return;
    }
    TempReturnStatesA.Add(spCurrentState);
    SetState(pCameraState);
}

void PlayerCamera::StopTempForced3rdPerson() {
    TESCameraState *pstate = PopState();
    if (spCurrentState.GetPtr() && spCurrentState->QID() == 8)
        SetState(pstate);
}

void PlayerCamera::StartBleedoutMode() {
    TESCameraState *pstate = spCurrentState.GetPtr();
    if (!pstate || spCurrentState != CameraStatesA[11].GetPtr()) {
        TESCameraState *pCameraState = CameraStatesA[11].GetPtr();
        if (pstate) {
            if (spCurrentState == CameraStatesA[6].GetPtr()) {
                TempReturnStatesA.Add(pCameraState);
                return;
            }
        }
        TempReturnStatesA.Add(spCurrentState);
        SetState(pCameraState);
    }
}

float PlayerCamera::GetDefaultFOV() const {
    if (spCurrentState.GetPtr()) {
        if (spCurrentState == CameraStatesA[0].GetPtr())
            return BSSceneGraph::fDefault1stPersonFOV.uValue.f;
        return BSSceneGraph::fDefaultWorldFOV.uValue.f;
    }
    return BSSceneGraph::fDefaultWorldFOV.uValue.f;
}

float PlayerCamera::GetAdjustedWorldFOV() const {
    float freturnVal = fWorldFOV;
    if (bAdjustFOV) {
        freturnVal += fFOVAdjustCurrent;
        if (!ShouldAdjust1stPersonFOVOnly(*this))
            freturnVal += fFOVAnimatorAdjust;
    }
    return freturnVal;
}

float PlayerCamera::GetAdjusted1stPersonFOV() const {
    float freturnFOV = f1stPersonFOV;
    if (bAdjustFOV)
        freturnFOV += fFOVAnimatorAdjust + fFOVAdjustCurrent;
    return freturnFOV;
}

void PlayerCamera::ResetFOVToDefaults() {
    f1stPersonFOV = BSSceneGraph::fDefault1stPersonFOV.uValue.f;
    fWorldFOV = BSSceneGraph::fDefaultWorldFOV.uValue.f;
}

bool PlayerCamera::GetCameraTarget(NiPointer<Actor> &arTarget) const {
    return BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, arTarget);
}

void PlayerCamera::ProcessWeaponDrawnChange(bool abDrawn) {
    ThirdPersonState *pstate = static_cast<ThirdPersonState *>(CameraStatesA[pPlayer->IsOnMount() ? 10 : 8].GetPtr());
    if (pstate)
        pstate->ProcessWeaponDrawnChange(abDrawn);
}

void PlayerCamera::SetCameraOverride(bool abEnable) {
    FirstPersonState *pstate = static_cast<FirstPersonState *>(CameraStatesA[0].GetPtr());
    if (pstate) {
        if (pstate->QCameraOverride() != abEnable) {
            pPlayer->SetBlendingOutFirstPersonRotationOffset(abEnable);
            pstate->SetCameraOverride(abEnable);
        }
    }
}

void PlayerCamera::Set1stPersonCameraPitchOverride(bool abEnable) {
    if (CameraStatesA[0].GetPtr())
        static_cast<FirstPersonState *>(CameraStatesA[0].GetPtr())->SetCameraPitchOverride(abEnable);
}

float PlayerCamera::GetSittingRotation() {
    FirstPersonState *pfst = static_cast<FirstPersonState *>(CameraStatesA[0].GetPtr());
    if (pfst)
        return pfst->QSittingRotation();
    return 0.0f;
}

void PlayerCamera::SetSittingRotation(float afNewRotation) {
    if (CameraStatesA[0].GetPtr())
        static_cast<FirstPersonState *>(CameraStatesA[0].GetPtr())->SetSittingRotation(afNewRotation);
}

bool PlayerCamera::CanActivateObjects() const {
    return bEnabled && (QCameraEquals(0) || (QCameraEquals(8) && !pPlayer->IsOnMount()) || QCameraEquals(10));
}

void PlayerCamera::SetFOVAdjust(float afAdjust, float afAnimSeconds) {
    if (afAdjust == fFOVAdjustTarget)
        return;
    fFOVAdjustTarget = afAdjust;
    if (afAnimSeconds <= 0.0f) {
        fFOVAdjustCurrent = afAdjust;
        fFOVAdjustPerSec = 0.0f;
    } else {
        fFOVAdjustPerSec = (afAdjust - fFOVAdjustCurrent) / afAnimSeconds;
    }
}

const NiPoint2 &PlayerCamera::GetMountStateFreeRotation() const {
    return static_cast<ThirdPersonState *>(CameraStatesA[10].GetPtr())->QFreeRotation();
}
