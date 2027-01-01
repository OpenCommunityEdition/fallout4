#pragma once
#include "bsdevices/bsinputevent.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiPoint3;
class NiQuaternion;
class TESCamera;
class TESCameraState;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
    virtual void Begin() {}
    virtual void End() {}
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &aspNextState) { aspNextState = 0; }
    virtual void GetRotation(NiQuaternion &arRotation) const { arRotation = NiQuaternion::ZERO; }
    virtual void GetTranslation(NiPoint3 &arTranslation) const { arTranslation = NiPoint3::ZERO; }
    virtual void SaveGame(BGSSaveFormBuffer *) {}
    virtual void LoadGame(BGSLoadFormBuffer *) {}
    virtual void Revert(BGSLoadFormBuffer *) {}
    TESCameraState(TESCamera &arCamera, unsigned int auiID) : rCamera(arCamera), uiID(auiID) {}
    virtual ~TESCameraState() {}
    unsigned int QID() { return uiID; }
protected:
    TESCamera & rCamera;  // 0x18
    unsigned int uiID;  // 0x20
};

class TransitionState : public TESCameraState {
public:
    TransitionState(TESCamera & arCamera, unsigned int auiID) :
        TESCameraState(arCamera, auiID),
        StartRotation(NiQuaternion::ZERO),
        EndRotation(NiQuaternion::ZERO),
        StartTranslation(NiPoint3::ZERO),
        EndTranslation(NiPoint3::ZERO),
        uiStartTime(0),
        fDuration(0.0f),
        Translation(NiPoint3::ZERO),
        fProgress(0.0f) {
    }
    virtual void GetTranslation(NiPoint3 &arTranslation) const { arTranslation = Translation; }
    void SetTarget(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> & aspTargetState, float afDuration);
    static void CorrectQuaternion(NiQuaternion & arQuat1, const NiQuaternion & arQuat2);
    float QProgress() const;
protected:
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> & aspNextState);
    virtual void Begin();
    NiQuaternion StartRotation;  // 0x28
    NiQuaternion EndRotation;  // 0x38
    NiPoint3 StartTranslation;  // 0x48
    NiPoint3 EndTranslation;  // 0x54
    unsigned __int64 uiStartTime;  // 0x60
    float fDuration;  // 0x68
    NiPoint3 Translation;  // 0x6c
    float fProgress;  // 0x78
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spTargetState;  // 0x80
};
