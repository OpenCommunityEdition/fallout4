#pragma once
#include "game/ai/camera/thirdpersonstate.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiMatrix3;
class NiQuaternion;
class TESCamera;
class TESCameraState;
class TESObjectREFR;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class FurnitureCameraState : public ThirdPersonState {
public:
    FurnitureCameraState(TESCamera &arCamera, unsigned int auiID)
        : ThirdPersonState(arCamera, auiID), fOrigSittingHeading(0.0f), FocusTranslate(NiPoint3::ZERO), fZoom(0.0f), fPitch(0.0f), fYaw(0.0f), bIgnoreFurnitureEnterStop(false),
          bUseCurrentHeading(false), bPrevAllowAutoVanity(false) {}
    virtual ~FurnitureCameraState();
    virtual void Begin();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    virtual void End();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void GetRotation(NiQuaternion & arRotation) const;
protected:
    void GetTranslation(NiPoint3 & arTranslation, const NiMatrix3 & arRotation) const;
public:
    virtual void GetTranslation(NiPoint3 & arTranslation) const;
    bool QIgnoreFurnitureEnter() const { return bIgnoreFurnitureEnterStop; }
    void SetIgnoreFurnitureEnter(bool abFlag) { bIgnoreFurnitureEnterStop = abFlag; }
    void SetFurniture(const TESObjectREFR * apFurniture);
protected:
    float fOrigSittingHeading;  // 0x138
    NiPoint3 FocusTranslate;  // 0x13c
    float fZoom;  // 0x148
    float fPitch;  // 0x14c
    float fYaw;  // 0x150
    bool bIgnoreFurnitureEnterStop;  // 0x154
    bool bUseCurrentHeading;  // 0x155
    bool bPrevAllowAutoVanity;  // 0x156
};
