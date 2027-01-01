#pragma once
#include "bsmain/bscullingprocess.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"

class BSShaderAccumulator;
class LocalMapCamera;
class NiCamera;
class NiNode;
class NiTexture;
class TESObjectCELL;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class LocalMapCamera : public TESCamera {
public:
    class DefaultState : public TESCameraState {
    public:
        DefaultState(TESCamera & arCamera, unsigned int auiID);
        virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
        virtual void Begin();
        void SetInitialPosition(const NiPoint3 & arInitialPos);
        const NiPoint3 & QInitialPosition();
        void SetMinFrustum(float afWidth, float afHeight);
        void SetZoom(float afZoom);
        void SetTranslation(const NiPoint3 & arTranslation);
    private:
        NiPoint3 InitialPosition;  // 0x28
        NiPoint3 Translation;  // 0x34
        float fZoom;  // 0x40
        float fMinFrustumHalfWidth;  // 0x44
        float fMinFrustumHalfHeight;  // 0x48
    };
    typedef BSTSmartPointer<LocalMapCamera::DefaultState, BSTSmartPointerIntrusiveRefCount> DefaultStateSmartPtr;
    LocalMapCamera();
    virtual ~LocalMapCamera();
    NiCamera *QRenderCamera() const { return spCamera; }
    void Reset();
    void SetInitialPosition(const NiPoint3 & arInitialPos);
    void FocusOnPosition(const NiPoint3 arFocusPos);
    float QZRotation() { return fZRotation; }
    void SetZRotation(float afRot);
    const NiPoint3 &QMaxExtent() const { return MaxExtent; }
    const NiPoint3 &QMinExtent() const { return MinExtent; }
    void SetExtents(const NiPoint3 & arMaxExtent, const NiPoint3 & arMinExtent);
    void SetMinFrustum(float afWidth, float afHeight);
    void SetZoom(float afZoom);
private:
    NiPoint3 MaxExtent;  // 0x38
    NiPoint3 MinExtent;  // 0x44
    BSTSmartPointer<LocalMapCamera::DefaultState, BSTSmartPointerIntrusiveRefCount> spDefaultState;  // 0x50
    NiPointer<NiCamera> spCamera;  // 0x58
    float fZRotation;  // 0x60
};

class LocalMapRenderer {
public:
    LocalMapRenderer(bool abIsCompanionMap);
    ~LocalMapRenderer();
    NiTexture * Render(bool aSaveToTexture);
    LocalMapCamera &QCamera() { return Camera; }
    BSCullingProcess &QCuller() { return Culler; }
    void SetRenderTarget(int);
    void SetRenderMode(int);
    void SetupFogOfWar();
    static void SetFogOfWarEnabled(bool abEnable) { bFogOfWarEnabled = abEnable; }
    static bool QFogOfWarEnabled() { return bFogOfWarEnabled; }
private:
    bool QIsCompanionRender() const { return iRenderTarget == 20; }
    void BuildFogOfWarOverlayForCell(TESObjectCELL *, unsigned short);
    static const unsigned short usFogOfWarSampleDensityInterior;
    static const unsigned short usFogOfWarSampleDensityExterior;
    static bool bFogOfWarEnabled;
    BSCullingProcess Culler;  // 0x0
    LocalMapCamera Camera;  // 0x1a0
    NiPointer<BSShaderAccumulator> spAccumulator;  // 0x208
    ImageSpaceShaderParam ImageSpaceParam;  // 0x210
    int iRenderTarget;  // 0x2a0
    int iRenderMode;  // 0x2a4
    NiPointer<NiNode> spFogOfWarOverlay;  // 0x2a8
};
