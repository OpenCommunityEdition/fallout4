#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/camera/tweenmenucamerastate.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/camera/tescamera.h"

class Actor;
class BGSCameraShot;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class InputEvent;
class NiAVObject;
class NiNode;
class NiPoint2;
class NiQuaternion;
class OtherEventEnabledEvent;
class PlayerCamera;
class TESCameraState;
class TESObjectCELL;
class TESObjectREFR;
class ThirdPersonState;
class UserEventEnabledEvent;
class hknpBSWorld;
class hknpBody;
class hknpShape;
struct IdleInputEvent;
template <class T> class BSSimpleList;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

enum CameraStates {
    CS_FIRSTPERSON,
    CS_AUTOVANITY,
    CS_VATS,
    CS_FREE,
    CS_IRONSIGHTS,
    CS_PCTRANSITION,
    CS_TWEEN,
    CS_ANIMATED,
    CS_THIRDPERSON,
    CS_FURNITURE,
    CS_MOUNT,
    CS_BLEEDOUT,
    CS_DIALOGUE,
    CS_COUNT,
};

class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<IdleInputEvent>, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent> {
public:
    PlayerCamera();
    virtual ~PlayerCamera();
    virtual void SetCameraRoot(NiNode * apCameraRoot);
    void UpdateCamera();
    void UpdateFreeCamera();
    void UpdateNonTrailerCamera() { spCurrentState->Update(spCurrentState); }
    void SetBowZoom(bool abZoomIn) { bBowZoomedIn = abZoomIn; }
    bool QBowZoom() { return bBowZoomedIn; }
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
    virtual void SetEnabled(bool abEnabled);
    virtual BSEventNotifyControl ProcessEvent(const OtherEventEnabledEvent &, BSTEventSource<OtherEventEnabledEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent &, BSTEventSource<UserEventEnabledEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const IdleInputEvent &, BSTEventSource<IdleInputEvent> *);
    bool GetCameraPosition(NiPoint3 & arPosition, bool abAddPlayerPos);
    void Get1stPersonCameraPosition(NiPoint3 & arPosition);
    void Get1stPersonGeometryOffset(NiPoint3 & arOffset) const;
    void Get1stPersonDampeningOffset(NiPoint3 & arOffset) const;
    float Get3rdPersonCameraEyeHeight();
    float QCameraHeading() const { return fHeading; }
    void UpdateCameraHeading();
    void ReturnToLastTempState() { SetState(PopState()); }
    bool QIsIn1stPerson() const { return QCameraEquals(0); }
    void Set1stPerson();
    void Force1stPerson();
    void Init1stPersonCamera3D(NiAVObject & ar3DRoot, NiAVObject * apCamera3D);
    void Clear1stPersonCamera3D();
    float GetSittingRotation();
    void SetSittingRotation(float afNewRotation);
    void SetSittingRotationPitch(float afRotation, float afPitch);
    bool GetIsIn3rdPerson() const { return spCurrentState ? spCurrentState->QID() >= 8 : false; }
    void StartTempForced3rdPerson();
    void StopTempForced3rdPerson();
    void Set3rdPerson();
    void Force3rdPerson();
    void Init3rdPersonCamera3D(NiAVObject & ar3DRoot);
    bool QFreeRotationMode() const;
    void Get3rdPersonShoulderOffset(NiPoint3 & arOffset, bool abIgnoreY);
    void Get3rdPersonRootOffset(NiPoint3 & arOffset);
    void ModFreeRotation(const NiPoint2 & arMod);
    void ToggleAnimatorMode();
    bool IsCameraDrivingLooking() const;
    NiAVObject * GetCameraNode() const;
    const NiPoint2 & GetMountStateFreeRotation() const;
    bool QIsInAutoVanity() const { return QCameraEquals(1); }
    void SetAllowAutoVanityMode(bool abFlag);
    bool QAllowAutoVanity() const { return bAllowAutoVanityMode; }
    void ForceAutoVanityMode();
    bool QIsInPipboyMode() const { return bPipboyMode; }
    void StartPipboyMode(bool abForcePipboyModeC);
    void StopPipboyMode();
    bool IsInVATSState() const { return QCameraEquals(CS_VATS) || Find(TempReturnStatesA, QCameraState(CS_VATS)) != 0xffffffff; }
    void StartVATSMode();
    void ForceVATSMode();
    void StopVATSMode();
    void SetSpecialCameraPosition(const NiPoint3 & arNewPosition);
    void SetSpecialCameraRotation(float afXRot, float afYRot, float afZRot);

    bool GetVATSReturnsTo1stPerson() {
        return QCameraEquals(CS_VATS) && Find(TempReturnStatesA, QCameraState(CS_FIRSTPERSON)) != 0xffffffff;
    }

    void StartPlayerDeathCamera();
    bool QIsInDialogueMode() const { return QCameraEquals(12); }
    void StartDialogueMode(bool abIsResume);
    void StopDialogueMode(bool abSwitchingTo1stP);
    bool QIsInFreeCameraMode() const { return QCameraEquals(3); }
    void ToggleFreeCameraMode(bool abFreezeTime);
    bool QIsInTrailerCameraMode() const { return bTrailerCameraMode; }
    void ToggleTrailerCameraMode();
    void UpdateTrailerCameraMode();
    bool QIsTransitioning() const { return QCameraEquals(5); }
    bool QIsInIronSights() const { return QCameraEquals(CS_IRONSIGHTS); }
    void StartIronSightsMode();
    void StopIronSightsMode();
    bool IsInFurnitureMode() const;
    void StartFurnitureMode(const TESObjectREFR * apFurnitureREFR);
    void StopFurnitureMode(bool abOnFurnitureEnter);
    bool QIsInTweenMenuMode() const { return spCurrentState != 0 && spCurrentState == CameraStatesA[6]; }
    void StartTweenMenuMode();
    void SetTweenCameraRotation(TweenMenuCameraState::TWEEN_CAMERA_POSITION aePosition);
    void ZoomInAndCloseTweenCamera();
    void StopTweenMenuMode();
    void StopTweenMenuModeForced();
    bool QIsInMountMode() const { return spCurrentState != 0 && spCurrentState == CameraStatesA[10]; }
    void StartMountMode(const NiPointer<Actor> & arspMount);
    void StopMountMode();
    bool QIsInBleedoutMode() const { return QCameraEquals(11); }
    void StartBleedoutMode();
    void StopBleedoutMode(bool abWasKnockDown);
    bool QIsInAnimatedMode() const { return QCameraEquals(7); }
    void StartAnimatedMode(const BSFixedString & arAnimatedBone, bool abApplyOffsets);
    void StopAnimatedMode();
    void GetDialogueCameraPrimary(NiPointer<TESObjectREFR> & aspPrimary);
    bool GetDialogueCameraEnteredFrom1stP();
    bool GetDialogueCameraAllow1stP();
    void SetDialogueCameraAllow1stP(bool abAllow1stP);
    bool GetDialogueCameraTryEventCam();
    void PlayDialogueCameraEventCam(BGSCameraShot * apCameraList, TESObjectREFR * apLocationRef, TESObjectREFR * apTargetRef);
    void PlayDialogueCameraEventCam(BSSimpleList<BGSCameraShot *> * apCameraList, TESObjectREFR * apLocationRef, TESObjectREFR * apTargetRef);
    NiQuaternion ApplyCameraShake(const NiQuaternion & arRotation);
    bool ApplyCameraCaster(const NiPoint3 & arFrom, NiPoint3 & arCameraPos, Actor *& arCollidedActorP, NiPoint3 * apCameraThroughPoint);
    void CollideAndFadeOutActor(NiPoint3 & arCollisionPoint, Actor *& arCollidedActorP, bool abFadeOutCloseActors);
    unsigned int GetCameraCasterCollisionGroup() const;
    hknpBodyId QCameraBodyId() const { return CameraBodyId; }
    const hknpBody * GetBody() const;
    void MovePhysicsBodyToWorld(TESObjectCELL *, TESObjectCELL *);
    void UpdateCameraRigidBodyPos();
    float GetDefaultFOV() const;
    float QWorldFOV() const { return fWorldFOV; }
    float GetAdjustedWorldFOV() const;
    void SetWorldFOV(float afNewFOV) { fWorldFOV = afNewFOV; }
    float Q1stPersonFOV() const { return f1stPersonFOV; }
    float GetAdjusted1stPersonFOV() const;
    void Set1stPersonFOV(float afNewFOV) { f1stPersonFOV = afNewFOV; }
    void ResetFOVToDefaults();
    void SetFOVAdjust(float afAdjust, float afAnimSeconds);
    void SetAnimatorFOVAdjust(float afAdjust) { fFOVAnimatorAdjust = afAdjust; }
    void SetAdjustFOVEnabled(bool abAdjust) { bAdjustFOV = abAdjust; }
    float QFOVAdjustCurrent() const { return fFOVAdjustCurrent; }
    float QFOVAdjustTarget() const { return fFOVAdjustTarget; }
    float QFOVAnimatorAjust() const { return fFOVAnimatorAdjust; }
    bool GetCameraTarget(NiPointer<Actor> & arTarget) const;
    void SetCameraTarget(Actor * apNewTarget);

    bool IsCameraTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahQueryTarget) const {
        return ahQueryTarget == hCameraTarget;
    }

    bool CanActivateObjects() const;
    void UpdateTargetLooking();
    void ProcessWeaponDrawnChange(bool abDrawn);
    void SetFreeCameraRotation(bool abFreeRot) { bFreeRotationReady = abFreeRot; }
    void SetCameraOverride(bool abEnable);
    void Set1stPersonCameraPitchOverride(bool abEnable);
    void SetZeroOutPitch(bool abEnable);
    void RestoreCollidedActorFade();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    bool AllowCharacterRotation() const;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> GetCameraCurrentState() const { return spCurrentState; }
    BSTSmallArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, 13> * GetCameraReturnArray() {
        return &TempReturnStatesA;
    }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QHiddenActor() const { return hSavedCollidedActor; }
    float QCollisionDistancePercentage() const { return fCollisionDistPercent; }
    static unsigned int SetReferenceCollisionGroupToCamera(TESObjectREFR & arReference);
    static void RestoreReferenceCollisionGroup(TESObjectREFR & arReference, unsigned int auiCollisionGroup);
    void SetPipboyMode(bool aValue) { bPipboyMode = aValue; }
protected:
    void StartAutoVanityMode();
    void StopAutoVanityMode();
    unsigned int GetIndexFromCameraState(const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &) const;
private:
    const TESCameraState * QCameraState(unsigned int auiState) const;
    TESCameraState * QCameraState(unsigned int auiState);
    bool QCameraEquals(unsigned int auiState) const;
    const ThirdPersonState * QThirdPersonCameraState(unsigned int auiState) const;
    ThirdPersonState * QThirdPersonCameraState(unsigned int auiState);
    TESCameraState * PushState(CameraStates aeState);
    TESCameraState * PushStateQuick(CameraStates aeState);
    TESCameraState * PopState();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;  // 0x64
    BSTSmallArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, 13> TempReturnStatesA;  // 0x68
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> CameraStatesA[13];  // 0xe0
    hknpBodyId CameraBodyId;  // 0x148
    hkRefPtr<hknpShape> spCameraShape;  // 0x150
    hkRefPtr<hknpBSWorld> spPhysicsWorld;  // 0x158
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSavedCollidedActor;  // 0x160
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollisionIgnoredReference;  // 0x164
    float fWorldFOV;  // 0x168
    float f1stPersonFOV;  // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;  // 0x174
    float fFOVAdjustPerSec;  // 0x178
    float fFOVAnimatorAdjust;  // 0x17c
    float fCollisionDistPercent;  // 0x180
    float fCurPlayerVisible;  // 0x184
    NiPoint3 bufferedCameraPos;  // 0x188
    float fHeading;  // 0x194
    float fTimeInPitchZero;  // 0x198
    float fOriginalPitchToZero;  // 0x19c
    unsigned int uiFurnitureCollisionGroup;  // 0x1a0
    bool bAllowAutoVanityMode;  // 0x1a4
    bool bBowZoomedIn;  // 0x1a5
    bool bFreeRotationReady;  // 0x1a6
    bool bCameraPosBuffered;  // 0x1a7
    bool bZeroOutPitch;  // 0x1a8
    bool bAdjustFOV;  // 0x1a9
    bool bTrailerCameraMode;  // 0x1aa
    bool bPipboyMode;  // 0x1ab
    bool bSavedFadeOutCloseActors;  // 0x1ac
};
