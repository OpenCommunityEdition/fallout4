#pragma once
#include "bscore/bstpoint3.h"
#include "bsmain/bsspring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/cameracaster.h"
#include "shared/camera/tescamerastate.h"

class NiAVObject;
class NiQuaternion;
class TESCamera;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTPointDefaultOps;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class VATSCameraState : public TESCameraState {
public:
    VATSCameraState(TESCamera & arCamera, unsigned int auiID);
    virtual ~VATSCameraState();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    virtual void GetRotation(NiQuaternion & arRotation) const;
    virtual void GetTranslation(NiPoint3 & arTranslation) const;
    void SetCameraRotation(float afXRot, float afYRot, float afZRot);
    void SetCameraTranslation(const NiPoint3 & arTranslation);
protected:
    CameraCollisionRig CollisionRig;  // 0x28
    BSTPoint3<float, BSTPointDefaultOps<float> > VATSRotation;  // 0x30
    NiPoint3 VATSTranslation;  // 0x3c
    NiAVObject * pPrevCamLocationObj;  // 0x48
    BSSpring::SpringState<float> CollisionAdjustment;  // 0x50
};
