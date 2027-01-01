#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/tescamerastate.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class ButtonEvent;
class InputEvent;
class NiAVObject;
class NiNode;
class NiQuaternion;
class TESCamera;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class FirstPersonState : public TESCameraState {
public:
    FirstPersonState(TESCamera &arCamera, unsigned int auiID)
        : TESCameraState(arCamera, auiID), LastPosition(FLT_MAX, FLT_MAX, FLT_MAX), LastFrameSpringVelocity(0.0f, 0.0f, 0.0f), p1stPersonCameraObj(0), p1stPersonFOVControl(0),
          fSittingRotation(0.0f), fSittingPitch(0.0f), fCurrPitchOffsetMult(1.0f), fPrevPitchOffsetMult(1.0f), fCurrentPitchOffset(0.0f), fTargetPitchOffset(0.0f),
          fIronSightsAnim(0.0f), DampeningWeight(1.0f), bCameraOverride(false), bCameraPitchOverride(false), bIsOffsettingPitch(true),
          bTogglePOVPressRegistered(false), bPrevInIronSights(false) {}
    virtual ~FirstPersonState();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    virtual void GetRotation(NiQuaternion & arRotation) const;
    virtual void GetTranslation(NiPoint3 & arTranslation) const;
    void Init3D(NiAVObject & ar3DRoot, NiAVObject * apCameraParent);
    void Clear3D();
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    bool QCameraOverride() const { return bCameraOverride; }
    void SetCameraOverride(bool abEnable) { bCameraOverride = abEnable; }
    void SetCameraPitchOverride(bool abEnable) { bCameraPitchOverride = abEnable; }
    float GetCameraPitchFromNode() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *);
    float QSittingRotation() { return fSittingRotation; }
    void SetSittingRotation(float afNewRotation) { fSittingRotation = afNewRotation; }
    float QSittingPitch() { return fSittingPitch; }
    void SetSittingPitch(float afValue) { fSittingPitch = afValue; }
    void GetDampeningOffset(NiPoint3 & arOffset) const {
        arOffset.x = DampeningOffset.x;
        arOffset.y = DampeningOffset.y;
        arOffset.z = DampeningOffset.z;
    }
    void GetGeometryOffset(NiPoint3 & arOffset) const;
protected:
    void UpdateSittingRotation();
    void Set3rdPersonSittingValues();
    float GetInitialPitchOffsetMult();
    void CalculatePitchOffsetMult(float afTarget);
    void UpdatePitchOffset();
    void CalculatePitchOffsetChaseValue();
    NiPoint3 LastPosition;  // 0x28
    NiPoint3 LastFrameSpringVelocity;  // 0x34
    NiPoint3 DampeningOffset;  // 0x40
    NiAVObject * p1stPersonCameraObj;  // 0x50
    NiNode * p1stPersonFOVControl;  // 0x58
    float fSittingRotation;  // 0x60
    float fSittingPitch;  // 0x64
    float fCurrPitchOffsetMult;  // 0x68
    float fPrevPitchOffsetMult;  // 0x6c
    float fCurrentPitchOffset;  // 0x70
    float fTargetPitchOffset;  // 0x74
    float fIronSightsAnim;  // 0x78
    float DampeningWeight;  // 0x7c
    bool bCameraOverride;  // 0x80
    bool bCameraPitchOverride;  // 0x81
    bool bIsOffsettingPitch;  // 0x82
    bool bTogglePOVPressRegistered;  // 0x83
    bool bPrevInIronSights;  // 0x84
};
