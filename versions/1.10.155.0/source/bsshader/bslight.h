#pragma once
#include <directxmath.h>
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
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
class NiTexture;
template <class T> class NiTListItem;

template <class T>
class FadeNodeListT : public NiTPointerList<T> {
    // TODO FadeNodeListT: DEPENDENT FadeNodeListT()
    // TODO FadeNodeListT: DEPENDENT FadeNodeListT(const FadeNodeListT<T> &)
    // TODO FadeNodeListT: DEPENDENT FadeNodeListT(const T &)
    // TODO ~FadeNodeListT: DEPENDENT ~FadeNodeListT()
    // TODO AddFence: DEPENDENT * AddFence()
    // TODO RemoveItem: DEPENDENT RemoveItem(BSFadeNode *, DEPENDENT *)
    // TODO DeleteAfterFence: DEPENDENT DeleteAfterFence(DEPENDENT *&, BSLight *)
    // TODO DetachFence: DEPENDENT DetachFence(DEPENDENT *&)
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
    virtual void SetLight(NiLight * apLight);
    virtual bool GetIsShadowLight() const;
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
    NiLight * GetLight() const;
    float GetLuminance() const;
    float UpdateLuminance(NiCamera * apCamera);
    float GetLuminanceAtPoint(const NiPoint3 & apPoint, NiLight * apIgnore);
    float GetLuminanceToBound(NiBound * apBound);
    float CalculateLuminanceToBound(const NiBound * apBound) const;
    bool GetPointLight() const;
    void SetAmbientLight(bool abAmbient);
    bool QAmbientLight() const;
    void SetDynamic(bool abDynamic);
    bool GetDynamic() const;
    void SetDynamicPosition(NiPoint3 abDynamicPosition);
    NiPoint3A GetDynamicPosition() const;
    float GetLODDimmer() const;
    unsigned int GetFrustumCull();
    void SetFrustumCull(unsigned int uiCull);
    void ShowDebugTexture(bool abShow);
    bool QShowDebugTexture();
    void InsertUnusedFence();
    void RemoveUnusedGeom();
    void ClearRenderPasses();
    void SetFrustumFOV(float afXFOV, float afYFOV, NiCamera * apCamera, float afNearClip, float afFarClip);
    void ComputeProjection(DirectX::XMFLOAT4X4A & aOutProj, const NiCamera * apCamera, const NiFrustum & akFrustum, bool abParabolic) const;
    BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator> & QRooms();
    BSTArray<BSPortal *, BSTArrayHeapAllocator> & QPortals();
    BSTArray<NiNode *, BSTArrayHeapAllocator> & QProcessedNodes();
    void SetPortalGraph(BSPortalGraph * apPortalGraph);
    BSPortalGraph * QPortalGraph();
    void RemoveFromPortalGraph();
    void SetCullingProcess(BSCullingProcess * apCullingProcess);
    BSCullingProcess * QCullingProcess();
    bool QPortalStrict();
    void SetPortalStrict(bool abPortalStrict);
    bool QAffectLand();
    void SetAffectLand(bool abAffectLand);
    bool QAffectWater();
    void SetAffectWater(bool abAffectWater);
    bool QDoLODFade() const;
    void SetLODFade(bool abLODFade);
    bool QSpecular() const;
    void SetSpecular(bool abSpecular);
    bool QAttenuationOnly() const;
    void SetAttenuationOnly(bool abAttenuationOnly);
    bool QIgnoreRoughness() const;
    void SetIgnoreRoughness(bool abIgnoreRoughness);
    bool QIgnoreRim() const;
    void SetIgnoreRim(bool abIgnoreRim);
    bool QOccluded() const;
    void SetOccluded(bool abOccluded);
    bool QTemporary() const;
    void SetTemporary(bool abTemporary);
    bool QStencilVolume() const;
    void SetStencilVolume(bool abStencilVolume);
    BSLensFlareRenderData * QLensFlare() const;
    void SetLensFlare(BSLensFlareRenderData * apLensFlare);
    BSLight::eShape QShape() const;
    void SetShape(BSLight::eShape aShape, float afParamX, float afParamY, float afParamZ, float afParamHX, float afParamHY, float afParamHZ);
    NiPointer<BSGeometry> QRenderGeometry() const;
    void SetFalloffPower(float afFalloffPower);
    float QFalloffPower() const;
    void SetCosSpotlightAngle(float afAngle);
    float QCosSpotlightAngle() const;
    void SetGoboTexture(NiTexture * apGoboTexture);
    NiTexture * QGoboTexture();
    void SetShapeCenterAndScale(float aCx, float aCy, float aCz, float aSx, float aSy, float aSz);
    const NiPoint3A QShapeCenter();
    const NiPoint3A QShapeScale();
    const NiMatrix3 & QShapeRotation() const;
    void SetShapeRotation(const NiMatrix3 & aRotation);
    void UpdateGoboProjection();
    unsigned int QLensFlareFrameCount() const;
    void SetLensFlareFrameCount(unsigned int aCount);
    unsigned int QLensFlareIndex() const;
    void SetLensFlareIndex(unsigned int aIndex);
    unsigned int QLensFlareLastFrame() const;
    void SetLensFlareLastFrame(unsigned int aVal);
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
