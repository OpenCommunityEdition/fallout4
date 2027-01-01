#pragma once
#include "bscore/bstpoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/tescamerastate.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class ButtonEvent;
class InputEvent;
class NiMatrix3;
class NiQuaternion;
class TESCamera;
class ThumbstickEvent;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTPointDefaultOps;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class FreeCameraState : public TESCameraState {
public:
    FreeCameraState(TESCamera &arCamera, unsigned int auiID)
        : TESCameraState(arCamera, auiID), Translation(NiPoint3::ZERO), Rotation(BSTPoint2<float>::ZERO), UpDown(BSTPoint2<float>::ZERO), LeftThumbstick(BSTPoint2<float>::ZERO),
          RightThumbstick(BSTPoint2<float>::ZERO), iWorldZDirection(0), bRunInput(false), bLockToZPlane(false) {}
    virtual ~FreeCameraState();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    virtual void GetRotation(NiQuaternion & arRotation) const;
protected:
    void GetTranslation(NiPoint3 &, const NiMatrix3 &);
public:
    virtual void GetTranslation(NiPoint3 & arTranslation) const;
    void SetRotation(const NiQuaternion & arRotation);
    void SetTranslation(const NiPoint3 & arTranslation) {
        Translation.x = arTranslation.x;
        Translation.y = arTranslation.y;
        Translation.z = arTranslation.z;
    }
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void UpdateMovement();
    NiPoint3 Translation;  // 0x28
    BSTPoint2<float, BSTPointDefaultOps<float> > Rotation;  // 0x34
    BSTPoint2<float, BSTPointDefaultOps<float> > UpDown;  // 0x3c
    BSTPoint2<float, BSTPointDefaultOps<float> > LeftThumbstick;  // 0x44
    BSTPoint2<float, BSTPointDefaultOps<float> > RightThumbstick;  // 0x4c
    short iWorldZDirection;  // 0x54
    bool bRunInput;  // 0x56
    bool bLockToZPlane;  // 0x57
};
