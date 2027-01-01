#pragma once
#ifdef BETAVERSION
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#endif
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bsshadermanager.h"
#include "gamebryo/corelibs/nimain/nialphaaccumulator.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFadeNode;
class BSGeometry;
class BSLight;
class BSRenderPass;
class BSShaderAccumulator;
class BSShaderProperty;
class NiBound;
class NiCamera;
class NiPoint3;
class NiRTTI;
class ShadowSceneNode;
namespace BSGraphics { class OcclusionQuery; }

struct SunOcclusionTest {
    SunOcclusionTest() {
        pOcclusionQuery = 0;
        bWaiting = false;
        fPercentOccluded = 0.0f;
        uiPixelCount = 0;
        uiFrameCount = 0;
    }
    BSGraphics::OcclusionQuery * pOcclusionQuery;  // 0x0
    float fPercentOccluded;  // 0x8
    unsigned int uiPixelCount;  // 0xc
    unsigned int uiFrameCount;  // 0x10
    bool bWaiting;  // 0x14
};

class BSShaderAccumulator : public NiAlphaAccumulator {
public:
#ifdef BETAVERSION
    struct DebugStats {
        DebugStats();
        void Reset();
        void AppendTo(DebugStats &);

        unsigned int uiTotalGeometry;
        unsigned int uiTotalTriangles;
        unsigned int uiTotalPasses;
        unsigned int uiTotalPassTriangles;
        unsigned int uiQueueMemory;
        BSTHashMap<const BSFadeNode *, unsigned int, BSTDefaultScatterTable> kFadeNodeTriMap;
        unsigned int uiMaxFadeNodeTri;
        unsigned int uiSkinnedTriangles;
        unsigned int uiTreeTriangles;
        unsigned int uiBlendedTriangles;
        unsigned int uiDistantLODTriangles;
    };
#endif
    enum WATER_SIDE {
        ABOVE_WATER,
        BELOW_WATER,
    };
    typedef bool (*REGISTEROBJECTFUNC)(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    typedef void (*FINISHACCUMULATINGFUNC)(BSShaderAccumulator *);
    virtual void FinishAccumulatingPreResolveDepth();
    virtual void FinishAccumulatingPostResolveDepth();
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeBatchRendererCreationType);
    virtual ~BSShaderAccumulator();
    virtual void StartAccumulating(const NiCamera * apCamera);
    virtual bool RegisterObject(BSGeometry * apGeometry);
    virtual void FinishAccumulating();
    static bool RegisterObject_Standard(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_Interface(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    static bool RegisterObject_Frozen(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    static bool RegisterObject_ScreenSplatter(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_LocalMap(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_ShadowMapOrMask(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_LODOnly(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_VatsMask(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_VatsQuery(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static bool RegisterObject_OcclusionMap(BSShaderAccumulator * apAccumulator, BSGeometry * apGeometry, BSShaderProperty * apShaderProp);
    static void IncrementPerGeomStats(BSShaderAccumulator * apAccumulator, BSRenderPass * apPass);
    static void FinishAccumulating_Standard(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_Standard_PreResolveDepth(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_Standard_PostResolveDepth(BSShaderAccumulator * apAccumulator);
    void RenderZPrepass();
    void RenderOpaqueDecals();
    void RenderBlendedDecals();
    static void FinishAccumulating_ScreenSplatter(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_ShadowMapOrMask(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_LODOnly(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_VatsMask(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_VatsMaskDebug(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_VatsQuery(BSShaderAccumulator * apAccumulator);
    static void FinishAccumulating_OcclusionMap(BSShaderAccumulator * apAccumulator);
    void Set1stPerson(bool ab1stPerson) { b1stPerson = ab1stPerson; }
    bool Q1stPerson() const { return b1stPerson; }
    void SetRenderDecals(bool abRenderDecals) { bRenderDecals = abRenderDecals; }
    bool QRenderDecals() const { return bRenderDecals; }
    void SetZPrePass(bool abZPrePass) { bZPrePass = abZPrePass; }
    bool QZPrePass() const { return bZPrePass; }
    void ClearDebugStats();
    void ClearRenderPasses();
    unsigned int GetRefractivePassCount();
    bool RenderNormals(NiCamera * ap1stPersonCamera, float af1stPersonNear, float af1stPersonFar, float afNear, float afFar);
    void ClearGroupPasses(int aeGroup, bool abFreePasses);
    static void ToggleRefractionDebugTexture() { bShowRefractionDebugTexture = !bShowRefractionDebugTexture; }
    virtual void StartGroupingAlphas(const NiBound & aBound, bool abZPrePass);
    virtual void StopGroupingAlphas();
    bool IsGroupingAlphas();
    bool IsAlphaGroupZPrePass();
    void DoSunOcclusionQueury(BSGeometry * apSunGeometry, unsigned int aiTestNumber, NiCamera * apCamera);
    void ResetSunOcclusion();
    float GetStoredSunOcclustionPercent() { return fPercentSunOccludedStored; }
    unsigned int GetSunOcclusionPixelCount();
    void ClearSunQueries();
    void ClearBloodSplatter();
    void ClearEffectPasses();
    static void SetRunBoundingSphereTests(bool abEnable, bool abReset) {
        bRunBoundingSphereOcclusion = abEnable;
        bResetBoundingSphereOcclusion = abReset;
    }
    static void SetDisplayBoundingSpheres(bool abShow) { bShowBoundingSpheres = abShow; }
    ShadowSceneNode * GetShadowSceneNode() const { return pActiveShadowSceneNode; }
    void SetShadowSceneNode(ShadowSceneNode * apShadowSceneNode) { pActiveShadowSceneNode = apShadowSceneNode; }
    const NiCamera * GetCamera() const { return m_pkCamera; }
    void RenderAllBatches();
    void RenderBatches(int aiShader, bool abAlphaPass, int aeGroup);
    void RenderBatchesInOrder(int aiShader, bool abAlphaPass);
    void ClearActivePasses(bool abForce);
    void RenderGeometryGroup(unsigned int auiGeometryGroup, bool abAlphaPass);
    void SortAlphaPasses();
    bool QPassesWithinRange(int aiShader, unsigned int auiStartRange, unsigned int auiEndRange);
    bool GetPassesInGroup(int aiGroup);
    BSShaderManager::etRenderMode GetRenderMode() { return eRenderMode; }
    void SetRenderMode(BSShaderManager::etRenderMode aeRenderMode) { eRenderMode = aeRenderMode; }
    void SetShadowLight(BSLight * apLight);
    BSLight * GetShadowLight();
    NiColorA QSilhouetteColor() { return kSilhouetteColor; }
    void SetSilhouetteColor(const NiColorA & aColor) {
        kSilhouetteColor.r = aColor.r;
        kSilhouetteColor.g = aColor.g;
        kSilhouetteColor.b = aColor.b;
        kSilhouetteColor.a = aColor.a;
    }
    static void SetSimpleWaterMode(bool abEnable) { bSimpleWaterMode = abEnable; }
    static bool QSimpleWaterMode() { return bSimpleWaterMode; }
    BSBatchRenderer * QBatchRenderer() { return &BatchRenderer; }
    unsigned int QDepthPassIndex() const { return uiDepthPassIndex; }
    void SetDepthPassIndex(unsigned int auiIndex) { uiDepthPassIndex = auiIndex; }
    void GetDebugStats(unsigned int & auiGeom, unsigned int & auiTri, unsigned int & auiPass, unsigned int & auiPassTri, unsigned int & auiMemory) {
#ifdef BETAVERSION
        auiGeom = Stats.uiTotalGeometry;
        auiTri = Stats.uiTotalTriangles;
        auiPass = Stats.uiTotalPasses;
        auiPassTri = Stats.uiTotalPassTriangles;
        auiMemory = Stats.uiQueueMemory;
#else
        auiGeom = 0;
        auiTri = 0;
        auiPass = 0;
        auiPassTri = 0;
        auiMemory = 0;
#endif
    }
#ifdef BETAVERSION
    void GetGroupDebugStats(unsigned int & auiSkinnedTri, unsigned int & auiTreeTri, unsigned int & auiBlendedTri, unsigned int & auiDistantLODTri) {
        auiSkinnedTri = Stats.uiSkinnedTriangles;
        auiTreeTri = Stats.uiTreeTriangles;
        auiBlendedTri = Stats.uiBlendedTriangles;
        auiDistantLODTri = Stats.uiDistantLODTriangles;
    }
#else
    void GetGroupDebugStats(unsigned int & auiSkinnedTri, unsigned int & auiTreeTri, unsigned int & auiBlendedTri, unsigned int & auiDistantLODTri);
#endif
    void GetFadeNodeDebugStats(const BSFadeNode *, unsigned int &, unsigned int &);
    void SetEyePosition(const NiPoint3 & aPosition) {
        kEyePosition.x = aPosition.x;
        kEyePosition.y = aPosition.y;
        kEyePosition.z = aPosition.z;
    }
    const NiPoint3A & QEyePosition() const { return kEyePosition; }
protected:
    void EvaluateSunOcclusionResults(unsigned int aiTestNumber);
public:
    void RenderAlphaGeometry();
protected:
    void RenderStencilAboveWater();
public:
    static const NiRTTI ms_RTTI;
    static bool (*pRegisterObjectFunc[39])(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    static bool (*RegisterObjectCurrent)(BSShaderAccumulator *, BSGeometry *, BSShaderProperty *);
    static void (*pFinishAccumulatingFunc[39])(BSShaderAccumulator *);
    static void (*FinishAccumulatingCurrent)(BSShaderAccumulator *);
#ifdef BETAVERSION
    static bool bFreezeGeometryBatch;
    static bool bFrozenBatchAcquired;
    static bool bFreezeCamera;
    static NiPoint3 kFrozenCameraTranslate;
    static bool bOverheadDebugGeometry;
#endif
protected:
    static bool bSimpleWaterMode;
    static bool bShowRefractionDebugTexture;
    static bool bRunBoundingSphereOcclusion;
    static bool bResetBoundingSphereOcclusion;
    static bool bShowBoundingSpheres;
#ifdef BETAVERSION
public:
    DebugStats Stats;
protected:
#endif
    unsigned int uiSunPixelCount;  // 0x58
    bool bWaitingForSunQueury;  // 0x5c
    float fPercentSunOccludedStored;  // 0x60
    SunOcclusionTest pSunTests[3];  // 0x68
    bool b1stPerson;  // 0xb0
    bool bZPrePass;  // 0xb1
    NiColorA kSilhouetteColor;  // 0xb4
    bool bRenderDecals;  // 0xc4
    BSBatchRenderer BatchRenderer;  // 0xc8
    unsigned int uicurrentPass;  // 0x548
    unsigned int icurrentBucket;  // 0x54c
    bool bcurrentActiveA;  // 0x550
    ShadowSceneNode * pActiveShadowSceneNode;  // 0x558
    BSShaderManager::etRenderMode eRenderMode;  // 0x560
    NiPointer<BSLight> spShadowLight;  // 0x568
    NiPoint3A kEyePosition;  // 0x570
    unsigned int uiDepthPassIndex;  // 0x580
#ifdef BETAVERSION
    BSTHashMap<NiAVObject *, bool, BSTDefaultScatterTable> kRegisterMap;
    BSSpinLock BSCPRegisterCrit;
#endif
#ifdef BETAVERSION
public:
    BSShaderAccumulator::DebugStats &GetStats();
    void IncrementTotalGeometry(BSShaderAccumulator::DebugStats &arStats);
    void IncrementTotalPasses(BSShaderAccumulator::DebugStats &arStats);
    void AddTotalTriangles(BSShaderAccumulator::DebugStats &arStats, unsigned int auiCount);
    void AddTotalPassTriangles(BSShaderAccumulator::DebugStats &arStats, unsigned int auiCount);
    void AddQueueMemory(BSShaderAccumulator::DebugStats &arStats, unsigned int auiQueue);
    void AddSkinnedTriangles(BSShaderAccumulator::DebugStats &arStats, unsigned int auiCount);
    void AddTreeTriangles(BSShaderAccumulator::DebugStats &arStats, unsigned int auiCount);
    void AddBlendedTriangles(BSShaderAccumulator::DebugStats &arStats, unsigned int auiCount);
    void AddDistantLODTriangles(BSShaderAccumulator::DebugStats &arStats, unsigned int auiCount);
    void SetFadeNodeDebugStats(BSShaderAccumulator::DebugStats &arStats, const BSFadeNode *apFadeNode, unsigned int auiFadeNodeTri);
#endif
};
