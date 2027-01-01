#pragma once
#include "shared/camera/tescamerastate.h"

class NiMatrix3;
class NiPoint3;
class NiQuaternion;
class TESCamera;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class AutoVanityState : public TESCameraState {
public:
    AutoVanityState(TESCamera &arCamera, unsigned int auiID) : TESCameraState(arCamera, auiID), fAutoVanityRot(0.0f) {}
    virtual ~AutoVanityState();
    virtual void Begin();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    virtual void End();
    virtual void GetRotation(NiQuaternion & arRotation) const;
protected:
    void GetTranslation(NiPoint3 & arTranslation, const NiMatrix3 & arRotation) const;
public:
    virtual void GetTranslation(NiPoint3 & arTranslation) const;
protected:
    float fAutoVanityRot;  // 0x28
};
