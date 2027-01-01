#pragma once
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "shared/camera/tescamerastate.h"

class TESCamera;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class TweenMenuCameraState : public TESCameraState {
public:
    enum TWEEN_CAMERA_POSITION {
        TCP_CENTER,
        TCP_UP,
        TCP_LEFT,
        TCP_RIGHT,
        TCP_DOWN,
        TCP_UP_SELECTED,
        TCP_LEFT_SELECTED,
        TCP_RIGHT_SELECTED,
        TCP_DOWN_SELECTED,
        TCP_SELECTED_OFFSET = 4,
    };
    TweenMenuCameraState(TESCamera & arCamera, unsigned int auiID);
    virtual ~TweenMenuCameraState() {}
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    virtual void GetRotation(NiQuaternion & arRotation) const;
    void SetRotation(const NiQuaternion & arRotation) {
        InitialRotation.m_fW = arRotation.m_fW;
        InitialRotation.m_fX = arRotation.m_fX;
        InitialRotation.m_fY = arRotation.m_fY;
        InitialRotation.m_fZ = arRotation.m_fZ;
    }
    void SetCameraPosition(TweenMenuCameraState::TWEEN_CAMERA_POSITION aeNewPosition);
    void ZoomInAndCloseCamera();
    bool QStateEnding() const { return bEndingState; }
protected:
    void UpdateInterpolation();
    NiQuaternion InitialRotation;  // 0x28
    float fInitialFOV;  // 0x38
    NiPoint2 CurrentAddedRot;  // 0x3c
    NiPoint2 TargetAddedRot;  // 0x44
    float fCurrentAddedFOV;  // 0x4c
    float fTargetAddedFOV;  // 0x50
    bool bEndingState;  // 0x54
};
