#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsmain/nibslodnodeenums.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFadeNode;
class BSFixedString;
class BSLeafAnimNode;
class BSTArrayHeapAllocator;
class BSTreeNode;
class INISettingCollection;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;
template <class T> class SettingT;

enum FlattenedGeometryDataFlags {
    FGD_CULLED = 1,
    FGD_ALWAYSDRAW,
    FGD_BEGINGROUPINGALPHAS = 4,
    FGD_ENDGROUPINGALPHAS = 8,
    FGD_NOSORTGROUPEDALPHAS = 16,
};

class BSFadeNode : public NiNode {
public:
    enum AppFrustrumResult {
        TestFrustrum,
        DontTestFrustrum,
    };
    struct FlattenedGeometryData {
        FlattenedGeometryData() : uiFlags(0) {}
        void SetFlags(unsigned int auiFlags, bool abTF) {
            if (abTF)
                uiFlags |= auiFlags;
            else
                uiFlags &= ~auiFlags;
        }
        bool GetFlags(unsigned int auiFlags) const { return (uiFlags & auiFlags) != 0; }
        unsigned int QFlags() const { return uiFlags; }
        const NiBound & QBound() const { return kBound; }
        void SetBound(const NiBound & arBound) {
            float fRadius = arBound.m_fRadius;
            kBound.m_kCenter = arBound.m_kCenter;
            kBound.m_fRadius = fRadius;
        }
        const NiPointer<BSGeometry> & QGeometry() const { return spGeometry; }
    private:
        NiBound kBound;  // 0x0
        NiPointer<BSGeometry> spGeometry;  // 0x10
        unsigned int uiFlags;  // 0x18
    };
    struct FadeUpdateData {
        FadeUpdateData(const NiCamera & arCamera) : Pos(arCamera.GetWorldTranslate()), fFadeAdjust(arCamera.GetLODAdjust()) {}
        FadeUpdateData();
        void operator=(const NiCamera &);
        NiPoint3 Pos;  // 0x0
        float fFadeAdjust;  // 0xc
    };
    enum MESH_LOD_FADING_MODE {
        MLOD_FADING_OUT_FIRST,
        MLOD_FADING_OUT,
        MLOD_NOT_FADING,
        MLOD_FADING_IN,
        MLOD_FADING_IN_FIRST,
    };
    virtual BSTreeNode * IsTreeNode() { return 0; }
    virtual const BSLeafAnimNode * IsLeafAnimNode() const { return 0; }
    virtual BSLeafAnimNode * IsLeafAnimNode() { return 0; }
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSFadeNode * pDest, NiCloningProcess & arCloneData);
    BSFadeNode(NiNode * apNode);
    BSFadeNode();
    virtual ~BSFadeNode();
    void Init();
    virtual BSFadeNode * IsFadeNode() { return this; }
    void OnVisible(const NiCamera & aCamera, bool abLockLightAdd);
    virtual void OnVisible(NiCullingProcess & arCuller);
    void OnVisibleFrameOnly();
    void OnVisibleFadeInOnly();
    bool UpdateFadeAmount(float afMaxAlpha, const BSFadeNode::FadeUpdateData & arData);
    void DetermineMeshLODLevel(float afDist);
    void GetMeshLODFadeDistances(float & afL1Dist, float & afL2Dist);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & arUpdateData, unsigned int aFlags);
    virtual void UpdateDownwardPass(NiUpdateData & arUpdateData, unsigned int aFlags);
    virtual void UpdateTransformAndBounds(NiUpdateData & arUpdateData);
    virtual void UpdateUpwardPass(NiUpdateData & arUpdateData);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    bool ShouldUpdate(NiCamera * apCamera, float afDistMult);
    void SetRange(float afNearDist, float afFarDist);
    void SetLODMultType(ENUM_LOD_MULT aeMultType);
    void ForceLODMultType(ENUM_LOD_MULT aeMultType) { eMultType = aeMultType; }
    void SetIgnoreFade(bool abIgnoreFade) {
        if (abIgnoreFade) {
            m_uFlags.SetBit(true, 0x8000);
            fCurrentFade = 1.0f;
        } else {
            m_uFlags.SetBit(false, 0x8000);
        }
    }
    void SetGeomArrayDirty() { m_uFlags.SetBit(true, 0x20000000); }
    bool IsVisible() const { return QIgnoreFade() || !bFadeEnabled || 0.0f < fCurrentFade; }
    bool IsFullyVisible() const { return (QIgnoreFade() || !bFadeEnabled || 1.0f <= fCurrentFade) ? true : false; }
    static void SetDrawFadingEnabled(bool abVal) { bDrawFadingEnabled = abVal; }
    static void SetFadeEnabled(bool abVal) {
        bFadeEnabled = abVal;
        bDrawFadingEnabled = abVal;
        iFadeEnableCounter = 0;
    }
    static bool GetFadeEnabled() { return bFadeEnabled; }
    static void ProcessFadeEnable() {
        if (!bFadeEnabled) {
            ++iFadeEnableCounter;
            if (iFadeEnableCounter > 20) {
                bFadeEnabled = true;
                bDrawFadingEnabled = true;
                iFadeEnableCounter = 0;
            }
        }
    }
    static bool GetDrawFadeEnabled() { return bDrawFadingEnabled; }
    bool CheckFadeRadius(NiCamera * apCamera);
    static void SetMinNearDistance(int);
    static int QMinNearDistance();
    static float QFadeOutMultiplier(ENUM_LOD_MULT aeType) { return pfFadeOutMultiplierA[aeType]; }
    static void SetFadeOutMultiplier(ENUM_LOD_MULT aeType, float afValue) { pfFadeOutMultiplierA[aeType] = afValue; }
    static const float * QFadeOutMultiplierAddr() { return &*BSFadeNode::pfFadeOutMultiplierA; }
    static const float * QMeshLODLevel1FadeAddr() { return &*BSFadeNode::fMeshLODLevel1Fade; }
    static const float * QMeshLODLevel2FadeAddr() { return &*BSFadeNode::fMeshLODLevel2Fade; }
    static float QMaxFadeIncrement() { return maxFadeIncrement; }
    void SetHasMovingSound(bool abVal) { m_uFlags.SetBit(abVal, 0x2000000000000); }
    bool QHasMovingSound() { return ((static_cast<unsigned __int64>(m_uFlags) >> 49) & 1) != 0; }
    static void AddMovingSoundCallback(NiAVObject * apObj);
    static void InitSDM();
    static void KillSDM();
    static void SetupSettings();
    static void SetApplicationDefinedFrustrumTestFunc(BSFadeNode::AppFrustrumResult (*apFn)(BSFadeNode *)) {
        pApplicationDefinedFrustrumTest = apFn;
    }
    static void SetFadeInTime(float afFadeTime) { fFadeInTime = afFadeTime; }
    static void SetFadeOutTime(float afFadeTime) { fFadeOutTime = afFadeTime; }
    static void SetFadeInThreshold(float afFadeIn) { fFadeInAlphaThreshold = afFadeIn; }
    static void SetFadeOutThreshold(float afFadeOut) { fFadeOutAlphaThreshold = afFadeOut; }
    static float QFadeOutThreshold() { return fFadeOutAlphaThreshold; }
    static float QFadeInThreshold() { return fFadeInAlphaThreshold; }
    static void SetDistanceMultiplier(float afDistanceMultiplier) { fDistanceMultiplier = afDistanceMultiplier; }
    static float QFadeInTime() { return fFadeInTime; }
    static float QFadeOutTime() { return fFadeOutTime; }
    static float QDistanceMultiplier() { return fDistanceMultiplier; }
    static void SetMeshLODEnabled(bool aEnabeld) { bMeshLODEnabled = aEnabeld; }
    void TurnFadeNodeOn() {
        fPreviousMaxA = 1.0f;
        fCurrentDecalFade = 1.0f;
        fCurrentFade = 1.0f;
        m_uFlags.SetBit(true, 0x2000000000);
    }
    void TurnFadeNodeOff() {
        fPreviousMaxA = 1.0f;
        fCurrentFade = 0.0f;
        fCurrentDecalFade = 0.0f;
        m_uFlags.SetBit(false, 0x2000000000);
    }
    bool QFadingFlag() { return ((static_cast<unsigned __int64>(m_uFlags) >> 37) & 1) != 0; }
    static void IncFadeCounter() { ++iFadeCounter; }
    static void SetFadeCounter(int);
    static int GetFadeCounter() { return iFadeCounter; }
    ENUM_LOD_MULT GetMultType() { return static_cast<ENUM_LOD_MULT>(eMultType); }
    void SetLODFadingOut(bool);
    bool QLODFadingOut() { return ((static_cast<unsigned __int64>(m_uFlags) >> 36) & 1) != 0; }
    void SetCurrentFade(float afFade) { fCurrentFade = afFade; }
    void SetPreviousMaxAlpha(float afMaxA) { fPreviousMaxA = afMaxA; }
    static void SetMeshLODLevel1Fade(float afFade, ENUM_LOD_MULT aeType);
    static void SetMeshLODLevel2Fade(float afFade, ENUM_LOD_MULT aeType);
    static float QMeshLODLevel1Fade(ENUM_LOD_MULT aeType);
    static float QMeshLODLevel2Fade(ENUM_LOD_MULT aeType);
    static void SetMeshLODFadeTime(float afTime);
    static float QMeshLODFadeBound() { return fMeshLODFadeBound; }
    static float QMeshLODFadePercent() { return fMeshLODFadePercent; }
    static BSFadeNode * FindParentFadeNode(NiAVObject * apObject);
    static void SetFadeDistanceOverride(float afDistance);
    static float QMeshLODFadeTime() { return fMeshLODFadeTime; }
    void SetFadeAmount(float afLevel) { fCurrentShaderLODLevel = afLevel; }
    bool QForceFadeOut() const { return ((static_cast<unsigned __int64>(m_uFlags) >> 38) & 1) != 0; }
    void ForceFadeOut() {
        m_uFlags.SetBit(false, 0x8000);
        m_uFlags.SetBit(true, 0x4000000000);
    }
    void SetNeedsLightingUpdate(bool abTF) { m_uFlags.SetBit(abTF, 0x200000000); }
    bool QNeedsLightingUpdate() const { return ((static_cast<unsigned __int64>(m_uFlags) >> 33) & 1) != 0; }
    void SetForceNoLightingUpdate(bool abTF) { m_uFlags.SetBit(abTF, 0x8000000000000); }
    bool QForceNoLightingUpdate() const { return ((static_cast<unsigned __int64>(m_uFlags) >> 51) & 1) != 0; }
    void SetMeshLODUseBoundScale(bool abTF);
    bool QMeshLODUseBoundScale() const { return ((static_cast<unsigned __int64>(m_uFlags) >> 32) & 1) != 0; }
    void SetMeshLODLevelChanged(bool abTF) { m_uFlags.SetBit(abTF, 0x80000000); }
    bool QMeshLODLevelChanged() const { return IsMeshLODLevelChanged(); }
    bool QMandatoryUpdate() const { return (QFlags() & MANDATORY_UPDATE) != 0; }
    void SetMandatoryUpdate(bool abVal) { m_uFlags.SetBit(abVal, 0x10000000); }
    bool QFirstPersonHiRes() const { return ((static_cast<unsigned __int64>(m_uFlags) >> 50) & 1) != 0; }
    void SetFirstPersonHiRes(bool abVal) { m_uFlags.SetBit(abVal, 0x4000000000000); }
    float GetFarDistanceSqr() const;
    float GetBoundRadius() const;
    float QCurrentFade() const { return fCurrentFade; }
    float QCurrentDecalFade() const { return fCurrentDecalFade; }
    bool QFading() const { return fCurrentFade > 0.0f && fCurrentFade < 1.0f; }
    float QCurrentShaderLODLevel() const { return fCurrentShaderLODLevel; }
    float QPreviousShaderLODLevel() const { return fPreviousShaderLODLevel; }
    unsigned int QCurrentMeshLODLevel() const { return ucCurrentMeshLODLevel; }
    bool IsMeshLODLevelChanged() const { return m_uFlags.GetBit(0x80000000); }
    unsigned int QCurrentMeshLODFadingLevel() const;
    bool IsMeshLODFading() const { return cMeshLODFadingLevel != 2; }
    float QMeshLODFadeAmount() const { return fMeshLODFadeAmount; }
    int QFrameCounter() const { return iFrameCounter; }
    static float QFadeDistanceOverride() { return fFadeDistanceOverride; }
    const BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator> & QGeomArray() { return kGeomArray; }
    const BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> & QMergedGeomBounds() { return MergedGeomBounds; }
    bool AtomicUpdateGeomArray(bool abBreak);
    bool UpdateGeomArray(unsigned int aRenderObjects);
    BSShaderPropertyLightData * QLightData() { return &kLightData; }
    void SetMergedGeomBoundArrayAllocSize(unsigned int aSize);
    void AddMergedGeomBound(const NiBound & aBound) { MergedGeomBounds.Add(aBound); }
protected:
    float ComputeFadeAmount(const BSFadeNode::FadeUpdateData & arData, float & afDist);
    void ComputeGeomArray();
    void ClearGeomArray();
    void MergeWorldBounds();
public:
    static const NiRTTI ms_RTTI;
    static SettingT<INISettingCollection> fLODMultTrees;
    static float fLODFadeOutObjectMult;
    static float fLODFadeOutItemMult;
    static float fLODFadeOutActorMult;
    static float fLODOverrideS;
    static float fActorAlphaFadeSeconds;
    static SettingT<INISettingCollection> fLODMultObjects;
    static SettingT<INISettingCollection> fLODMultItems;
    static SettingT<INISettingCollection> fLODMultActors;
    static BSFixedString * pFadeNodeAnimName;
    static NiPointer<BSFadeNode> spNullFadeNode;
#ifdef BETAVERSION
    static unsigned int uiLightingUpdates;
#endif

    // Both stop when the functor returns false.
    template <class Functor>
    void ForEachGeometry(const Functor &aFunctor) const {
        for (const FlattenedGeometryData &arData : kGeomArray) {
            if (!aFunctor(arData.QGeometry()))
                break;
        }
    }

    template <class Functor>
    void ForEachGeomArrayItem(const Functor &aFunctor) const {
        for (const FlattenedGeometryData &arData : kGeomArray) {
            if (!aFunctor(arData))
                break;
        }
    }

protected:
    static float pfFadeOutMultiplierA[11];
    static BSFadeNode::AppFrustrumResult (*pApplicationDefinedFrustrumTest)(BSFadeNode *);
    static bool bFadeEnabled;
    static bool bDrawFadingEnabled;
    static bool bMeshLODEnabled;
    static SettingT<INISettingCollection> iMinNearDistance;
    static NiPointer<NiAlphaProperty> spFadeAlpha;
    static float fFadeInTime;
    static float fFadeOutTime;
    static float fFadeInAlphaThreshold;
    static float fFadeOutAlphaThreshold;
    static float fMeshLODLevel1Fade[11];
    static float fMeshLODLevel2Fade[11];
    static float fInteriorMeshLODLevel1Fade[11];
    static float fInteriorMeshLODLevel2Fade[11];
    static float fFadeDistanceOverride;
    static float fMeshLODFadeTime;
    static float fMeshLODFadeBound;
    static float fMeshLODFadePercent;
    static float fDistanceMultiplier;
    static float maxFadeIncrement;
    static int iFadeCounter;
    static int iFadeEnableCounter;
    BSShaderPropertyLightData kLightData;  // 0x140
    BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;  // 0x168
    BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> MergedGeomBounds;  // 0x180
    float fNearDistSqr;  // 0x198
    float fFarDistSqr;  // 0x19c
    float fCurrentFade;  // 0x1a0
    float fCurrentDecalFade;  // 0x1a4
    float fBoundRadius;  // 0x1a8
    float fTimeSinceUpdate;  // 0x1ac
    int iFrameCounter;  // 0x1b0
    float fPreviousMaxA;  // 0x1b4
    float fCurrentShaderLODLevel;  // 0x1b8
    float fPreviousShaderLODLevel;  // 0x1bc
};
