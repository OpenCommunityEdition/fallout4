#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/camera/tescamerastate.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class ButtonEvent;
class InputEvent;
class NiAVObject;
class NiMatrix3;
class NiNode;
class TESCamera;
class bhkWorld;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class ThirdPersonState : public TESCameraState {
public:
    virtual void ProcessWeaponDrawnChange(bool abDrawn);
    virtual bool GetFreeRotationMode() const;
    virtual void SetFreeRotationMode(bool abCameraEnable, bool abModifyRotation);
protected:
    virtual void UpdateRotation();
    virtual void HandleLookInput(const NiPoint2 & arInput);
public:
    ThirdPersonState(TESCamera & arCamera, unsigned int auiID);
    virtual ~ThirdPersonState() {}
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    virtual void GetRotation(NiQuaternion & arRotation) const;
    virtual void GetTranslation(NiPoint3 & arTranslation) const;
    void Init3D(NiAVObject & ar3DRoot);
    void InitTransition(bool abDolly);
protected:
    void UpdateTranslation(const NiMatrix3 & arRotation, NiAVObject * apTargetBone);
public:
    void UpdateTranslation();
    void GetShoulderOffset(NiPoint3 & arOffset, bool abIgnoreY);
    void GetRootOffset(NiPoint3 & arOffset);
    NiAVObject * QCameraNode() { return p3rdPersonCameraObj; }
    const NiPoint2 & QFreeRotation() const { return FreeRotation; }
    void SetFreeRotation(const NiPoint2 & arRotation) { FreeRotation = arRotation; }
    void ModFreeRotation(const NiPoint2 & arMod) {
        FreeRotation.x = arMod.x + FreeRotation.x;
        FreeRotation.y = arMod.y + FreeRotation.y;
    }
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    void SetPreserveFreeRotation(bool abFlag) { bPreserveRotation = abFlag; }
    void ToggleAnimatorMode() { bAnimatorMode = bAnimatorMode == false; }
    bool QAnimatorMode() const { return bAnimatorMode; }
    void SetAnimatedBone(NiAVObject * apBone, bool abBlendAnimation);
    void SetAnimatedBoneName(const BSFixedString &);
    void SetApplyOffsets(bool abApplyOffsets) { bApplyOffsets = abApplyOffsets; }
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *);
    static void SetSkipDialogueCamera(bool abValue) { bSkipDialogueCamera = abValue; }
    static bool QSkipDialogueCamera() { return bSkipDialogueCamera; }
    void SetZoomOffset(float afZoomOffset) { fCurrentZoomOffset = afZoomOffset; }
    float QZoomOffset() const { return fCurrentZoomOffset; }
    void SetPitchZoomOffset(float afZoomOffset) { fPitchZoomOffset = afZoomOffset; }
    float QPitchZoomOffset() const { return fPitchZoomOffset; }
    float QCurrentYaw() const { return fCurrentYaw; }
protected:
    void UpdateOffsets();
    void HandleFreeRotationInput(const NiPoint2 & arInput);
    void Set1stPersonSittingValues();
    void HandleCameraCollision(NiAVObject * apTargetBone);
    bool CameraParentUpdate(NiAVObject * apObj);
    void GetSideCastPosition(NiPoint3 & arSideOffset, NiPoint3 & arCasterOrigin, const NiPoint3 & arCasterEnd, bhkWorld * apWorld, const bool aInPowerArmor, const bool aUseScreenSpaceMovement);
    void SearchForClosestCollisionPoint(NiPoint3 & arCasterOrigin, const NiPoint3 & arTargetAngles, bhkWorld * apWorld, float & arClosestDistance, NiPoint3 & arClosestPosition);
    void UpdateAnimationDelta(NiPoint3 & arTranslation, NiMatrix3 & arRotation);
    float GetTargetYawHelper(NiPointer<Actor> & arspTarget);
    static bool bSkipDialogueCamera;
    NiQuaternion Rotation;  // 0x28
    NiQuaternion AnimationRotation;  // 0x38
    NiPoint3 Translation;  // 0x48
    NiPoint3 PreCollisionTranslation;  // 0x54
    NiPoint3 TargetShoulderOffset;  // 0x60
    NiPoint3 CurrentShoulderOffset;  // 0x6c
    NiPoint3 AnimationTranslation;  // 0x78
    NiPoint3 LastTranslation;  // 0x84
    NiPoint3 RootOffset;  // 0x90
    NiPoint3 SideOffsetCollisionBlend;  // 0x9c
    NiPoint3 NearestHit;  // 0xa8
    NiPoint3 NearestHitDir;  // 0xb4
    NiPoint2 FreeRotation;  // 0xc0
    BSFixedString AnimatedBoneName;  // 0xc8
    NiAVObject * p3rdPersonCameraObj;  // 0xd0
    NiNode * p3rdPersonFOVControl;  // 0xd8
    NiPointer<NiAVObject> spAnimatedBone;  // 0xe0
    float fTargetZoomOffset;  // 0xe8
    float fCurrentZoomOffset;  // 0xec
    float fTargetYaw;  // 0xf0
    float fCurrentYaw;  // 0xf4
    float fCameraHeightAdjust;  // 0xf8
    float fSavedZoomOffset;  // 0xfc
    float fPitchZoomOffset;  // 0x100
    float fZoomChange;  // 0x104
    NiPoint2 _StartTogglePOVFreeRot;  // 0x108
    float fCollisionRecoveryFactor;  // 0x110
    float fSavedCollisionPercent;  // 0x114
    float fAnimationBlend;  // 0x118
    float fAnimationBlendDirection;  // 0x11c
    float fSearchDistanceBlend;  // 0x120
    float fSearchLastCameraYaw;  // 0x124
    bool bFreeRotationEnabled;  // 0x128
    bool bZoomingInto1st;  // 0x129
    bool bShow3rdPersonModel;  // 0x12a
    bool bPreserveRotation;  // 0x12b
    bool bAnimatorMode;  // 0x12c
    bool bApplyOffsets;  // 0x12d
    bool bTogglePOVPressRegistered;  // 0x12e
    bool bWasUsingScreenSpaceLastFrame;  // 0x12f
    bool bIronSights;  // 0x130
};
