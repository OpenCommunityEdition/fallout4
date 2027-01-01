#pragma once
#include "bssystem/bstsmartpointer.h"
#include "shared/camera/tescamerastate.h"

class NiPoint3;
class NiQuaternion;
class TESCamera;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class PlayerCameraTransitionState : public TESCameraState {
public:
    enum InterpolationType {
        LINEAR,
        SMOOTHSTEP,
    };
    PlayerCameraTransitionState(TESCamera &arCamera, unsigned int auiID)
        : TESCameraState(arCamera, auiID), uiStartTime(0), uiDuration(0), eInterpolation(LINEAR), bUpdateStartState(false),
          bUpdateEndState(false) {}
    void SetTargets(const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> & arStartState, const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> & arEndState, unsigned int auiDuration, PlayerCameraTransitionState::InterpolationType aeInterpType);
    void SetStateUpdate(bool abUpdateStart, bool abUpdateEnd) {
        bUpdateStartState = abUpdateStart;
        bUpdateEndState = abUpdateEnd;
    }
    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> & QStartState();
    const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> & QEndState();
    virtual void GetRotation(NiQuaternion & arRotation) const;
    virtual void GetTranslation(NiPoint3 & arTranslation) const;
protected:
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> & aspNextState);
    virtual void Begin();
    unsigned __int64 uiStartTime;  // 0x28
    unsigned int uiDuration;  // 0x30
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spStartState;  // 0x38
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spEndState;  // 0x40
    PlayerCameraTransitionState::InterpolationType eInterpolation;  // 0x48
    bool bUpdateStartState;  // 0x4c
    bool bUpdateEndState;  // 0x4d
};
