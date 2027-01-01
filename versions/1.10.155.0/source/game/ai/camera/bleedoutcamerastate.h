#pragma once
#include "bsaudio/bssoundhandle.h"
#include "game/ai/camera/thirdpersonstate.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAVObject;
class NiPoint3;
class NiQuaternion;
class TESCamera;
class TESCameraState;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BleedoutCameraState : public ThirdPersonState {
public:
    BleedoutCameraState(TESCamera &arCamera, unsigned int auiID)
        : ThirdPersonState(arCamera, auiID), RotationMtx(NiMatrix3::IDENTITY), fZoom(200.0f), fPitch(0.52359879f), fYaw(0.0f), bUseCurrentHeading(false) {}
    virtual ~BleedoutCameraState() {}
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    void GetRotationMtx(NiMatrix3 & arRotation) const;
    void GetTargetPos(NiPoint3 & arTargetPos) const;
private:
    void UpdateRotation(NiQuaternion & arRotation, float afHeadingOffset) const;
    bool UpdateTranslation(NiPoint3 & arTranslation, const NiMatrix3 & arRotation) const;
    NiMatrix3 RotationMtx;  // 0x140
    float fZoom;  // 0x170
    float fPitch;  // 0x174
    float fYaw;  // 0x178
    float fRandHeading;  // 0x17c
    NiPointer<NiAVObject> spAnimatedBone;  // 0x180
    BSSoundHandle ActiveSound;  // 0x188
    bool bUseCurrentHeading;  // 0x190
};
