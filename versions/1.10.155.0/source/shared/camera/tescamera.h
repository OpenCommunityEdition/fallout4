#pragma once
#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiNode;
class TESCamera;
class TESCameraState;
template <class T> class BSTPointDefaultOps;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void SetCameraRoot(NiNode * apCameraRoot);
    virtual void SetEnabled(bool abEnabled);
    virtual void Update();
protected:
    TESCamera(const TESCamera &);
public:
    TESCamera();
    void AddRotationInput(float afPitch, float afYaw);
    const BSTPoint2<float, BSTPointDefaultOps<float> > & QRotationInput() { return RotationInput; }
    void AddTranslationInput(float afX, float afY, float afZ);
    const BSTPoint3<float, BSTPointDefaultOps<float> > & QTranslationInput() { return TranslationInput; }
    void AddZoomInput(float afZoom);
    const float QZoomInput() { return fZoomInput; }
    bool GetCameraRoot(NiPointer<NiNode> & aspRoot);
    bool QEnabled() const { return bEnabled; }
protected:
    TESCamera & operator=(const TESCamera &);
    void SetState(const BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> & apState) { SetState(apState.GetPtr()); }
    void SetState(TESCameraState * apState);
    BSTPoint2<float, BSTPointDefaultOps<float> > RotationInput;  // 0x8
    BSTPoint3<float, BSTPointDefaultOps<float> > TranslationInput;  // 0x10
    float fZoomInput;  // 0x1c
    NiPointer<NiNode> spCameraRoot;  // 0x20
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;  // 0x28
    bool bEnabled;  // 0x30
};
