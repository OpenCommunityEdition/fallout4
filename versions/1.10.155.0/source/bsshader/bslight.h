#pragma once
#include <directxmath.h>
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"

class BSCullingProcess;
class BSFadeNode;
class BSGeometry;
class BSLensFlareRenderData;
class BSLight;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiBound;
class NiCamera;
class NiCullingProcess;
class NiFrustum;
class NiLight;
class NiNode;
class NiPoint3;
template <class T> class NiTListItem;

template <class T>
class FadeNodeListT : public NiTPointerList<T> {
public:
    FadeNodeListT();
    FadeNodeListT(const FadeNodeListT<T> &);
    FadeNodeListT(const T &arEmptyElement);
    ~FadeNodeListT();
    void *AddFence();
    void RemoveItem(BSFadeNode *apNode, void *apFence);
    void DeleteAfterFence(void *&arpFence, BSLight *apLight);
    void DetachFence(void *&arpFence);

private:
    NiTListItem<T> * pFence;
};

class BSLight : public NiRefObject {
public:
    enum eFrustumCull {
        BSL_NONE,
        BSL_POSX,
        BSL_NEGX,
        BSL_POSY = 4,
        BSL_NEGY = 8,
        BSL_POSZ = 16,
        BSL_NEGZ = 32,
        BSL_TILED = 254,
        BSL_ALL,
    };
    enum eShape {
        BSL_SHAPE_NONE,
        BSL_SHAPE_SCREENQUAD,
        BSL_SHAPE_SPHERE,
        BSL_SHAPE_HEMISPHERE,
        BSL_SHAPE_OVOID,
        BSL_SHAPE_BOX,
        BSL_SHAPE_CONE,
    };
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    virtual void SetLight(NiLight * apLight);
    virtual bool GetIsShadowLight() const { return false; }
    virtual void GetProjection(unsigned int, DirectX::XMFLOAT4X4A &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
private:
    BSLight(const BSLight &);
public:
    BSLight();
    virtual ~BSLight();
    unsigned int TestFrustumCull(NiCullingProcess & arCuller);
    void AddLightToRoomAndPortals(BSPortalGraphEntry * apPortalGraphEntry, BSMultiBoundRoom * apRoom, bool abAddVisibility);
    void RemoveLightFromRoomAndPortals(BSPortalGraphEntry * apPortalGraphEntry, BSMultiBoundRoom * apRoom);
    void AddObject(NiAVObject * apAVObject, BSCullingProcess * apCullingProcess, bool abActiveOnly);
    void AddObjectCullVis(NiAVObject * apAVObject, BSCullingProcess * apCullingProcess, bool abActiveOnly);
    void AddFadeNode(BSFadeNode * apFadeNode);
    void AddFadeNodeLocked(BSFadeNode * apFadeNode);
    void RemoveObject(NiAVObject * apAVObject);
    void RemoveFadeNode(BSFadeNode * apGeom);
    void RemoveAllObjects();
    bool BoundWithinLightRadius(const NiBound & apBound, NiLight * apLight, float afRadiusScale) const;
    static void InitSDM();
    static void KillSDM();
    NiLight * GetLight() const { return spLight; }
    float GetLuminance() const { return fLuminance; }
    float UpdateLuminance(NiCamera * apCamera);
    float GetLuminanceAtPoint(const NiPoint3 & apPoint, NiLight * apIgnore);
    float GetLuminanceToBound(NiBound * apBound);
    float CalculateLuminanceToBound(const NiBound * apBound) const;
    bool GetPointLight() const { return bPointLight; }
    void SetAmbientLight(bool abAmbient) { bAmbientLight = abAmbient; }
    bool QAmbientLight() const { return bAmbientLight; }
    void SetDynamic(bool abDynamic) { bDynamicLight = abDynamic; }
    bool GetDynamic() const { return bDynamicLight; }
    void SetDynamicPosition(NiPoint3 abDynamicPosition) {
        bPointPosition.x = abDynamicPosition.x;
        bPointPosition.y = abDynamicPosition.y;
        bPointPosition.z = abDynamicPosition.z;
    }
    NiPoint3A GetDynamicPosition() const { return bPointPosition; }
    float GetLODDimmer() const { return fLODDimmer; }
    unsigned int GetFrustumCull() { return usFrustumCull; }
    void SetFrustumCull(unsigned int uiCull) { usFrustumCull = uiCull; }
    void ShowDebugTexture(bool abShow) { bShowDebugTexture = abShow; }
    bool QShowDebugTexture() { return bShowDebugTexture; }
    void InsertUnusedFence();
    void RemoveUnusedGeom();
    void ClearRenderPasses();
    void SetFrustumFOV(float afXFOV, float afYFOV, NiCamera * apCamera, float afNearClip, float afFarClip);
    void ComputeProjection(DirectX::XMFLOAT4X4A & aOutProj, const NiCamera * apCamera, const NiFrustum & akFrustum, bool abParabolic) const;
    BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator> & QRooms() { return kMultiboundRooms; }
    BSTArray<BSPortal *, BSTArrayHeapAllocator> & QPortals() { return kPortals; }
    BSTArray<NiNode *, BSTArrayHeapAllocator> & QProcessedNodes() { return kProcessedNodes; }
    void SetPortalGraph(BSPortalGraph * apPortalGraph) { pPortalGraph = apPortalGraph; }
    BSPortalGraph * QPortalGraph() { return pPortalGraph; }
    void RemoveFromPortalGraph();
    void SetCullingProcess(BSCullingProcess * apCullingProcess) { pCullingProcess = apCullingProcess; }
    BSCullingProcess * QCullingProcess() { return pCullingProcess; }
    bool QPortalStrict() { return bPortalStrict; }
    void SetPortalStrict(bool abPortalStrict) { bPortalStrict = abPortalStrict; }
    bool QAffectLand() { return bAffectLand; }
    void SetAffectLand(bool abAffectLand) { bAffectLand = abAffectLand; }
    bool QAffectWater() { return bAffectWater; }
    void SetAffectWater(bool abAffectWater) { bAffectWater = abAffectWater; }
    bool QDoLODFade() const { return bLODFade; }
    void SetLODFade(bool abLODFade) { bLODFade = abLODFade; }
    bool QSpecular() const { return bSpecular; }
    void SetSpecular(bool abSpecular) {
        bSpecular = abSpecular;
        if (abSpecular)
            bAttenuationOnly = false;
    }
    bool QAttenuationOnly() const { return bAttenuationOnly; }
    void SetAttenuationOnly(bool abAttenuationOnly) {
        bAttenuationOnly = abAttenuationOnly;
        if (abAttenuationOnly)
            bSpecular = false;
    }
    bool QIgnoreRoughness() const { return bIgnoreRoughness; }
    void SetIgnoreRoughness(bool abIgnoreRoughness) { bIgnoreRoughness = abIgnoreRoughness; }
    bool QIgnoreRim() const { return bIgnoreRim; }
    void SetIgnoreRim(bool abIgnoreRim) { bIgnoreRim = abIgnoreRim; }
    bool QOccluded() const { return bOccluded; }
    void SetOccluded(bool abOccluded) { bOccluded = abOccluded; }
    bool QTemporary() const;
    void SetTemporary(bool abTemporary) { bTemporary = abTemporary; }
    bool QStencilVolume() const { return bStencilVolume; }
    void SetStencilVolume(bool abStencilVolume) { bStencilVolume = abStencilVolume; }
    BSLensFlareRenderData * QLensFlare() const { return pLensFlare; }
    void SetLensFlare(BSLensFlareRenderData * apLensFlare) { pLensFlare = apLensFlare; }
    BSLight::eShape QShape() const { return kShape; }
    void SetShape(BSLight::eShape aShape, float afParamX, float afParamY, float afParamZ, float afParamHX, float afParamHY, float afParamHZ);
    NiPointer<BSGeometry> QRenderGeometry() const;
    void SetFalloffPower(float afFalloffPower) { fRadius = afFalloffPower < 1.0f ? 1.0f : afFalloffPower; }
    float QFalloffPower() const { return fRadius; }
    void SetCosSpotlightAngle(float afAngle) { fCenterAndHalfExtents[1] = afAngle; }
    float QCosSpotlightAngle() const { return fCenterAndHalfExtents[1]; }
    void SetGoboTexture(NiTexture * apGoboTexture) { spGoboTexture = apGoboTexture; }
    NiTexture * QGoboTexture() { return spGoboTexture; }
    void SetShapeCenterAndScale(float aCx, float aCy, float aCz, float aSx, float aSy, float aSz);
    const NiPoint3A QShapeCenter() { return NiPoint3A(fRadius, fSpotParam[1], fCenterAndHalfExtents[2]); }
    const NiPoint3A QShapeScale() { return NiPoint3A(fCenterAndHalfExtents[3], fCenterAndHalfExtents[4], fCenterAndHalfExtents[5]); }
    const NiMatrix3 & QShapeRotation() const { return kShapeRotation; }
    void SetShapeRotation(const NiMatrix3 & aRotation) { kShapeRotation = aRotation; }
    void UpdateGoboProjection();
    unsigned int QLensFlareFrameCount() const { return LensFlareFrameCount; }
    void SetLensFlareFrameCount(unsigned int aCount) { LensFlareFrameCount = aCount; }
    unsigned int QLensFlareIndex() const { return LensFlareIndex; }
    void SetLensFlareIndex(unsigned int aIndex) { LensFlareIndex = aIndex; }
    unsigned int QLensFlareLastFrame() const { return LensFlareLastFrame; }
    void SetLensFlareLastFrame(unsigned int aVal) { LensFlareLastFrame = aVal; }
    void CreateConeGeometry();
protected:
    void ParseObjectAddRadiusRec(NiAVObject * apObject, BSCullingProcess * apCullingProcess, bool abActiveOnly);
    void ParseObjectAddRadius(NiAVObject * apObject, BSCullingProcess * apCullingProcess, bool abActiveOnly);
    void ParseObjectRemove(NiNode * apNode);
    void SetPointLight(bool abPointLight);
    bool FrustumFrustumIntersection(const NiCamera * apCamera1, NiCamera * apCamera2);
    void UpdateGeometryForShadowLight_Recurse(NiAVObject * apObject);
    static NiPointer<BSFadeNode> spFadeNodeListFenceObject;
    float fLODDimmer;  // 0x10
    float fLuminance;  // 0x14
    unsigned int usFrustumCull;  // 0x18
    DirectX::XMFLOAT4X4A kGoboProjection;  // 0x20
    NiMatrix3 kShapeRotation;  // 0x60
    NiPoint3A bPointPosition;  // 0x90
    union {
        float fCenterAndHalfExtents[6];  // 0xa0
        float fRadius;  // 0xa0
        float fSpotParam[2];  // 0xa0
    };
    NiPointer<NiLight> spLight;  // 0xb8
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;  // 0xc0
    BSSpinLock FadeNodeListLock;  // 0xe0
    void * kGeomListFence;  // 0xe8
    BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator> kMultiboundRooms;  // 0xf0
    BSTArray<BSPortal *, BSTArrayHeapAllocator> kPortals;  // 0x108
    BSTArray<NiNode *, BSTArrayHeapAllocator> kProcessedNodes;  // 0x120
    BSPortalGraph * pPortalGraph;  // 0x138
    BSCullingProcess * pCullingProcess;  // 0x140
    NiPointer<BSGeometry> spGeometry;  // 0x148
    NiPointer<NiCamera> spCamera;  // 0x150
    NiPointer<NiTexture> spGoboTexture;  // 0x158
    unsigned int uiAddFadeNodeLock;  // 0x160
    unsigned int LensFlareLastFrame;  // 0x164
    unsigned int LensFlareFrameCount;  // 0x168
    unsigned int LensFlareIndex;  // 0x16c
    bool bPointLight;  // 0x170
    bool bAmbientLight;  // 0x171
    bool bDynamicLight;  // 0x172
    bool bPortalStrict;  // 0x173
    bool bShowDebugTexture;  // 0x174
    bool bAffectLand;  // 0x175
    bool bAffectWater;  // 0x176
    bool bLODFade;  // 0x177
    bool bSpecular;  // 0x178
    bool bAttenuationOnly;  // 0x179
    bool bIgnoreRoughness;  // 0x17a
    bool bIgnoreRim;  // 0x17b
    bool bOccluded;  // 0x17c
    bool bStencilVolume;  // 0x17d
    bool bTemporary;  // 0x17e
    BSLight::eShape kShape;  // 0x180
    BSLensFlareRenderData * pLensFlare;  // 0x188
};
