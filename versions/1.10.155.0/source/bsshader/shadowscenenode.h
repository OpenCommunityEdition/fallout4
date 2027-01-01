#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceentrydb.h"
#ifdef BETAVERSION
#include "bsmain/bsmultistreaminstancetrishape.h"
#endif
#include "bsshader/bslight.h"
#include "bsshader/bsshadermanager.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "sdk/directx/include/d3dx9math.h"
#ifdef BETAVERSION
class NiNode;
#endif
#undef small // rpcndr.h defines it, Havok has variables of this name

class BSBitFieldHeapAllocator;
class BSCompoundFrustum;
class BSCullingProcess;
class BSFadeNode;
class BSFogProperty;
class BSLensFlareRenderData;
class BSMultiBound;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSMultiBoundShape;
class BSPortal;
class BSPortalGraph;
class BSPortalSharedNode;
class BSShadowDirectionalLight;
class BSShadowLight;
class BSTArrayHeapAllocator;
class DECAL_CREATION_DATA;
class NiAVObject;
class NiCamera;
class NiCullingProcess;
class NiDirectionalLight;
class NiFrustumPlanes;
class NiLight;
class NiPoint3;
class NiRTTI;
class ShadowSceneNode;
template <class T> class BSBitField;
namespace BSDeferredDecal { class BSDFDecal; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

namespace BSDeferredDecal {

class BSDFDecal : public NiRefObject {
public:
    BSDFDecal(const NiPoint3 & aOrigin, const NiMatrix3 & aProjection, DECAL_CREATION_DATA & arDecalData, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * ahTextureHandles, unsigned short auiStencilRef);
    BSDFDecal(const NiPoint3 & aOrigin, const NiMatrix3 & aProjection, float afWidth, float afHeight, float afDepth, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * ahTextureHandles, unsigned char aucSubTex, unsigned short auiStencilRef, NiAVObject * apDynamicObject, float aParallaxOcclusionScale, bool aParallaxOcclusionShadows, unsigned char aMaxParralaxOcclusionSteps);
    virtual ~BSDFDecal();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    const BSMultiBound * QMultibound() const { return pMultibound; }
    const NiPoint3A & QOrigin() const { return kOrigin; }
    float QDecalWidth() const { return fDecalWidth; }
    float QDecalHeight() const { return fDecalHeight; }
    float QDecalDepth() const { return fDecalDepth; }
    const NiMatrix3 & QProjection() const { return kProjection; }
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hTextureHandles[10];  // 0x10
    NiPointer<NiAVObject> spDynamicObject;  // 0x60
private:
    BSMultiBound * pMultibound;  // 0x68
    NiMatrix3 kProjection;  // 0x70
    NiPoint3A kOrigin;  // 0xa0
    float fDecalWidth;  // 0xb0
    float fDecalHeight;  // 0xb4
    float fDecalDepth;  // 0xb8
public:
    float fParallaxOcclusionScale;  // 0xbc
    float fAlpha;  // 0xc0
    unsigned short uiStencilRef;  // 0xc4
    unsigned char ucSubTex;  // 0xc6
    unsigned char maxParralaxOcclusionSteps;  // 0xc7
    bool bMultiplicative;  // 0xc8
    bool bUseGBufferNormals;  // 0xc9
    bool bIsFirstInstance;  // 0xca
    bool bIntersectFrustrum;  // 0xcb
    bool bParallaxOcclusionShadows;  // 0xcc
};

}  // namespace BSDeferredDecal

class ShadowSceneNode : public NiNode {
public:
    enum eChildNodes {
        SSN_CHILDNODE_SKY,
        SSN_CHILDNODE_WEATHER,
        SSN_CHILDNODE_LOD,
        SSN_CHILDNODE_OBJECTLOD,
        SSN_CHILDNODE_NAVMESH,
        SSN_CHILDNODE_MPS,
        SSN_CHILDNODE_GRASS,
        SSN_CHILDNODE_PARTICLE_SHADER,
        SSN_CHILDNODE_MULTIBOUND,
        SSN_CHILDNODE_PORTALSHARED,
        SSN_CHILDNODE_NVIDIA_FLEX_DEBRIS,
        SSN_CHILDNODE_COUNT,
    };
    struct LIGHT_CREATE_PARAMS {
        LIGHT_CREATE_PARAMS() :
            bDynamic(false),
            bShadowLight(false),
            bPortalStrict(false),
            bAffectLand(true),
            bAffectWater(true),
            bLODFade(true),
            fFOV(1.0f),
            fFalloff(1.0f),
            fNearPlane(5.0f),
            fShadowBias(0.05f),
            fRadius(128.0f),
            pRestrictedScene(0),
            bSpecular(true),
            bAttenuationOnly(false),
            bIgnoreRoughness(false),
            bIgnoreRim(false),
            bAmbientOnly(false),
            bVolumetric(false),
            fVolumetricIntensity(0.0f),
            bIsGodrayEmitter(false),
            fGodrayIntensity(1.0f),
            fGodrayNearClipDistance(-1.0f),
            uiGodrayGridResolution(1),
            pLensFlare(0),
            kShape(BSLight::BSL_SHAPE_SPHERE),
            pGoboTexture(0) {
        }
        bool bDynamic;  // 0x0
        bool bShadowLight;  // 0x1
        bool bPortalStrict;  // 0x2
        bool bAffectLand;  // 0x3
        bool bAffectWater;  // 0x4
        bool bLODFade;  // 0x5
        float fFOV;  // 0x8
        float fFalloff;  // 0xc
        float fNearPlane;  // 0x10
        float fShadowBias;  // 0x14
        float fRadius;  // 0x18
        NiAVObject * pRestrictedScene;  // 0x20
        bool bSpecular;  // 0x28
        bool bAttenuationOnly;  // 0x29
        bool bIgnoreRoughness;  // 0x2a
        bool bIgnoreRim;  // 0x2b
        bool bAmbientOnly;  // 0x2c
        bool bVolumetric;  // 0x2d
        float fVolumetricIntensity;  // 0x30
        bool bIsGodrayEmitter;  // 0x34
        float fGodrayIntensity;  // 0x38
        float fGodrayNearClipDistance;  // 0x3c
        unsigned int uiGodrayGridResolution;  // 0x40
        BSLensFlareRenderData * pLensFlare;  // 0x48
        BSLight::eShape kShape;  // 0x50
        NiTexture * pGoboTexture;  // 0x58
        NiPoint3 kPrimitiveCenter;  // 0x60
        NiPoint3 kPrimitiveHalfExtents;  // 0x6c
        NiMatrix3 kPrimitiveRot;  // 0x80
    };
    struct LightListEntry {
        BSLight * pLight;  // 0x0
        float fLuminance;  // 0x8
    };
    typedef BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> LightList;
    virtual const NiRTTI * GetRTTI() const;
    ShadowSceneNode(unsigned int auiLightQueueAddSize, unsigned int auiLightQueueRemoveSize);
    virtual ~ShadowSceneNode();
    virtual void OnVisible(NiCullingProcess & arCuller);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void PreOnVisible(BSCullingProcess & arCuller);
    void PostOnVisible(BSCullingProcess & arCuller);
    void AddLight(BSLight * apLight);
    BSLight * AddLight(NiLight * apLight, const ShadowSceneNode::LIGHT_CREATE_PARAMS & abDynamic);
    BSLight * AddLight(NiLight * apLight, bool abDynamic);
    BSLight * AddQueuedLight(BSLight * apLight);
    void AddDecal(BSDeferredDecal::BSDFDecal * apDecal);
    void RemoveDecal(BSDeferredDecal::BSDFDecal * apDecal);
    unsigned int AddAllLightsFromNode_Recurse(NiNode * apNode, float afDefaultRadius);
    void RemoveLight(const NiPointer<BSLight> & apLight);
    void RemoveLight(NiLight * apLight);
    void RemoveQueuedLight(const NiPointer<BSLight> & apSSLight);
    bool RemoveLightsFromObject(BSFadeNode * apFadeNode);
    void ProcessQueuedLights(BSCullingProcess * apCullingProcess);
    void ProcessQueuedRemovals();
    static void ProcessAllQueuedLights(BSCullingProcess * apCullingProcess);
    void RemoveAllLights();
    void RemoveObject(BSFadeNode * apObject, bool abAlwaysRenderChild, bool abQueueAlwaysRenderDetach);
    void UpdateQueuedLight(BSLight * apSSLight);
    void UpdateLightHavokCaster(BSLight * apSSLight);
    void UpdateDynamicLight(BSLight *);
    void UpdateDynamicLight(NiLight *);
    void UpdateQueuedDynamicLight(BSLight * apSSLight);
    static bool UpdateQueuedObjectLightingStart(BSFadeNode *, const ShadowSceneNode *, bool, bool, bool, bool);
    static bool UpdateQueuedObjectLightingStart(NiAVObject * apObject, ShadowSceneNode * apSceneNode, bool abActiveLightsOnly, bool abSingleLightList);
    static bool UpdateQueuedObjectLighting(BSFadeNode *, const ShadowSceneNode *, bool, const BSMultiBoundRoom *, const BSPortalSharedNode *, bool);
    static bool UpdateQueuedObjectLightingList(BSFadeNode *, const ShadowSceneNode *, ShadowSceneNode::LightListEntry *, bool, bool);
protected:
    template <bool bLock> static bool UpdateQueuedObjectLightingT(BSFadeNode *, const ShadowSceneNode *, const BSMultiBoundRoom *, const BSPortalSharedNode *);
    template <bool bLock> static bool UpdateQueuedObjectLightingListT(BSFadeNode *, ShadowSceneNode::LightListEntry *);
public:
    void SetSunLight(NiDirectionalLight * apLight);
    void SetCloudSunLight(NiDirectionalLight * apLight);
    void SetLocalSunLight(NiDirectionalLight * apLight);
    BSLight * GetLight(unsigned int apLight) const;
    BSLight * GetLight(NiLight * apLight);
    BSLight * GetQueuedLight(NiLight * apLight);
    BSShadowLight * GetShadowLight(unsigned int auiIndex) const;
    BSLight * GetAmbientLight(unsigned int auiIndex) const;
    void SetWetnessEnvMap(const NiPointer<NiTexture> & wetnessEnvMap);
    NiTexture * GetWetnessEnvMap() { return spWetnessEnvMap; }
    BSDeferredDecal::BSDFDecal * GetDecal(unsigned int);
    BSLight * GetSunLight() const { return pSunLight; }
    BSLight * GetCloudSunLight() const;
    BSShadowDirectionalLight * GetShadowSunLight() const { return pSunShadowLight; }
    BSLight * GetLocalSunLight() const { return pLocalSunLight; }
    void SetSceneGraphIndex(unsigned char acSceneGraphIndex) {
        cSceneGraphIndex = acSceneGraphIndex;
        BSShaderManager::SetShadowSceneNode(acSceneGraphIndex, this);
    }
    unsigned char GetSceneGraphIndex();
    float GetLuminanceAtPoint(NiPoint3 apPoint, int & inumberlights, float & afAmbientLum, float & afDirectionalLum, NiLight * apIgnore, const BSBitField<BSBitFieldHeapAllocator> * apShadowLightMask);
    BSLight * GetFirstLight();
    unsigned short GetLightCount() const { return lLightList.QSize(); }
    unsigned short GetActiveLightCount();
    unsigned short GetShadowLightCount() const;
    unsigned int GetAmbientLightCount() const;
    unsigned short GetDecalCount() const;
    void SetShadowAccumFlag(BSShadowLight * apLight, unsigned int auiIndex, unsigned int auiCount);
    BSShadowLight * GetShadowLightForAccumIndex(unsigned int auiAccumIndex);
    void InvalidateShadowAccumFlags();
    unsigned int GetShadowAccumCount();
    bool IsShadowLightActive(NiLight * apLight);
    unsigned int Q1stPersonShadowMask() const;
    void Set1stPersonShadowMask(unsigned int);
    unsigned int QVisibleNonShadowLightCount() { return uiVisibleNonShadowLights; }
    unsigned int QVisibleShadowLightCount() { return uiVisibleShadowLights; }
    unsigned int QVisibleAmbientLightCount() { return uiVisibleAmbientLights; }
    void FindAndCullLight(NiNode * apNode, bool abCull, bool abRemove);
    bool GetDisableLightUpdate() { return bDisableLightUpdate; }
    void SetDisableLightUpdate(bool abDisableLightUpdate) { bDisableLightUpdate = abDisableLightUpdate; }
    bool QAlwaysUpdateLights() { return bAlwaysUpdateLights; }
    void SetAlwaysUpdateLights(bool abValue) { bAlwaysUpdateLights = abValue; }
    void EnableTestLight(unsigned int auiIndex, NiCamera * apCamera, float afRadius, float afMagnitude);
    void ClearVisibilityData();
    void UpdateRoomAndPortalVisibility(BSMultiBoundRoom * apRoom, BSCullingProcess * apCullProc, const NiFrustumPlanes & apPlanes, bool abFirstRoom, bool abSimple);
    BSCompoundFrustum * BuildSharedCompoundFrustum(BSCullingProcess * apCullingProcess, BSPortal * apPortal);
    void UpdateOcclusionPlaneVisibility(NiCamera * apCamera);
    void UpdateMultiboundVisibility(BSMultiBoundShape * apMultibound, const NiPoint3 & akViewPoint, BSCullingProcess & akCuller);
    void UpdateMultiboundVisibility(BSMultiBoundNode * apMultibound, const NiPoint3 & akViewPoint, BSCullingProcess & akCuller);
    bool QWireframe() const { return bWireframe; }
    void SetWireframe(bool abTF) { bWireframe = abTF; }
    bool QOpaqueWireframe() const { return bOpaqueWireframe; }
    void SetOpaqueWireframe(bool abTF) { bOpaqueWireframe = abTF; }
    void ToggleWireframe() {
        bOpaqueWireframe = false;
        bWireframe = !bWireframe;
    }
    void SetFogProperty(BSFogProperty * apFog);
    BSFogProperty * GetFogProperty() { return spFog; }
    void ComputeAverageLightPos(const NiPoint3 & aTargetCenter, const NiPoint3 & aTargetDir);
    const NiPoint3 & QAverageLightPos() const;
    BSMultiBoundNode * QSelectedMultiBound();
    void SetSelectedMultiBound(BSMultiBoundNode * apMultiBound);
    BSPortalGraph * QPortalGraph() { return pBSPortalGraph; }
    void SetPortalGraph(BSPortalGraph * apBSPortalGraph);
    void SetLightingOffset(const NiPoint3 & kOffset) { kLightingOffset = kOffset; }
    const NiPoint3 & QLightingOffset() const { return kLightingOffset; }
    void SetEyePosition(const NiPoint3 & aPosition) { kEyePosition = aPosition; }
    const NiPoint3 & QEyePosition();
    void SetWetnessLevel(float afWetnessLevel);
    float QWetnessLevel() const { return fWorldWetnessLevel; }
    void SetRainLevel(float afRainLevel) { fWorldRainLevel = afRainLevel; }
    float QRainLevel() const { return fWorldRainLevel; }
    static void RemoveFadeNodeFromPropertyLights(BSFadeNode * apFadeNode);
    void SetWindMagnitude(float afValue) { fWindMagnitude = afValue; }
    float QWindMagnitude() const { return fWindMagnitude; }
protected:
    void RemoveQueuedObject(NiAVObject * apObject);
    void RemoveObjectRecurse(NiNode * apNode);
    void FindAndCullLightRecurse(NiNode * apNode, bool abCull, bool abRemove);
    unsigned int UpdateLightList(BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> & arLightList, BSCullingProcess * apCullingProcess);
public:
    static const NiRTTI ms_RTTI;
#ifdef BETAVERSION
    static const int SSN_DBGSTAT_OBJECTROOMLIGHTING;
    static const int SSN_DBGSTAT_OBJECTPORTALLIGHTING;
    static const int SSN_DBGSTAT_OBJECTFULLLIGHTING;
    static const int SSN_DBGSTAT_OBJREFACTIVE;
    static const int SSN_DBGSTAT_OBJRECACTIVE;
    static const int SSN_DBGSTAT_OBJREFFULL;
    static const int SSN_DBGSTAT_OBJRECFULL;
    static const int SSN_DBGSTAT_MISSEDLIGHTUPDATE;
    static const int SSN_DBGSTAT_COUNT;
    static int DebugStats[8];
#endif
    static const float HEMISPHERE_FOV_RAD;
    static const float OMNI_FOV_RAD;
    bool bFrustumAddedToVis;  // 0x140
    float fStoredFarClip;  // 0x144
protected:
    unsigned int uiVisibleNonShadowLights;  // 0x148
    unsigned int uiVisibleShadowLights;  // 0x14c
    unsigned int uiVisibleAmbientLights;  // 0x150
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;  // 0x158
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lShadowLightList;  // 0x170
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lAmbientLightList;  // 0x188
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;  // 0x1a0
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;  // 0x1b8
    BSSpinLock SSNLightQueueCrit;  // 0x1d0
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator> DecalList;  // 0x1d8
    BSNonReentrantSpinLock DecalListLock;  // 0x1f0
    BSLight * pSunLight;  // 0x1f8
    BSLight * pCloudSunLight;  // 0x200
    BSShadowDirectionalLight * pSunShadowLight;  // 0x208
    BSLight * pLocalSunLight;  // 0x210
    NiPoint3 AverageLightPos;  // 0x218
    unsigned char cSceneGraphIndex;  // 0x224
    bool bDisableLightUpdate;  // 0x225
    bool bWireframe;  // 0x226
    bool bOpaqueWireframe;  // 0x227
    bool bAlwaysUpdateLights;  // 0x228
    NiPointer<BSFogProperty> spFog;  // 0x230
    BSPortalGraph * pBSPortalGraph;  // 0x238
    BSTArray<BSShadowLight *, BSTArrayHeapAllocator> lShadowLightAccum;  // 0x240
    unsigned int ui1stPersonShadowMask;  // 0x258
    D3DXMATRIX kPrevViewProjTransform[2];  // 0x25c
    NiPoint3 kPrevViewTranslate[2];  // 0x2dc
    unsigned int uiPrevTransformIndex;  // 0x2f4
    float fWorldWetnessLevel;  // 0x2f8
    float fWorldRainLevel;  // 0x2fc
#ifdef BETAVERSION
    float fForceWetness;
#endif
public:
    NiPoint3 kLightingOffset;  // 0x300
protected:
    NiPoint3 kEyePosition;  // 0x30c
    bool bAllowLightRemoveQueues;  // 0x318
    NiPointer<NiTexture> spWetnessEnvMap;  // 0x320
#ifdef BETAVERSION
    NiPointer<BSMultiBoundNode> spSelectedMultiBound;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lTestLights;
    NiPointer<NiNode> spDebugNode;
    int iEnableDebugGeometry;
    NiPointer<NiCamera> spFrozenCamera;
    const NiCamera *spRestoreCamera;
    NiPointer<BSMultiStreamInstanceTriShape> spTestCloud;
    unsigned int kTestCloudHandle;
    bool bUnlitPreviewMode;
#endif
    float fWindMagnitude;  // 0x328
#ifdef BETAVERSION
public:
    NiCamera *QFrozenCamera();
    NiNode *QDebugNode();
    void AddDebugGeometryFrustum(const NiCamera *apCamera, const char *apName);
    bool ToggleCloudTest();
    void SetForceWetness(float afWetness);
    float QForceWetness();
    void SetUnlitMode(bool);
    bool QUnlitMode();
#endif
};
