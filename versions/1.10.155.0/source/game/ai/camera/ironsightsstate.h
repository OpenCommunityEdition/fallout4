#pragma once
#include "shared/camera/tescamerastate.h"

class NiAVObject;
class NiPoint3;
class NiQuaternion;
class TESCamera;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class IronSightsState : public TESCameraState {
public:
    IronSightsState(TESCamera &arCamera, unsigned int auiID) : TESCameraState(arCamera, auiID), pCameraObject(0) {}
    virtual ~IronSightsState();
    virtual void Begin();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    virtual void GetRotation(NiQuaternion & arRotation) const;
    virtual void GetTranslation(NiPoint3 & arTranslation) const;
    void SetCameraObject(NiAVObject * apObj) { pCameraObject = apObj; }
protected:
    NiAVObject * pCameraObject;  // 0x28
};
