#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsmain/nibslodnodeenums.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLeafAnimNode;
class BSTArrayHeapAllocator;
class BSTreeNode;
class INISettingCollection;
class NiAVObject;
class NiAlphaProperty;
class NiCamera;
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
        FlattenedGeometryData();
        void SetFlags(unsigned int auiFlags, bool abTF);
        bool GetFlags(unsigned int auiFlags) const;
        unsigned int QFlags() const;
        const NiBound & QBound() const;
        void SetBound(const NiBound & arBound);
        const NiPointer<BSGeometry> & QGeometry() const;
    private:
        NiBound kBound;  // 0x0
        NiPointer<BSGeometry> spGeometry;  // 0x10
        unsigned int uiFlags;  // 0x18
    };
    struct FadeUpdateData {
        FadeUpdateData(const NiCamera & arCamera);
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
    virtual BSTreeNode * IsTreeNode();
    virtual const BSLeafAnimNode * IsLeafAnimNode() const;
    virtual BSLeafAnimNode * IsLeafAnimNode();
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSFadeNode * pDest, NiCloningProcess & arCloneData);
    BSFadeNode(NiNode * apNode);
    BSFadeNode();
    virtual ~BSFadeNode();
    void Init();
    virtual BSFadeNode * IsFadeNode();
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
    bool ShouldUpdate(NiCamera * apCamera, float afDistMult);
    void SetRange(float afNearDist, float afFarDist);
    void SetLODMultType(ENUM_LOD_MULT aeMultType);
    void ForceLODMultType(ENUM_LOD_MULT aeMultType);
    void SetIgnoreFade(bool abIgnoreFade);
    void SetGeomArrayDirty();
    bool IsVisible() const;
    bool IsFullyVisible() const;
    static void SetDrawFadingEnabled(bool abVal);
    static void SetFadeEnabled(bool abVal);
    static bool GetFadeEnabled();
    static void ProcessFadeEnable();
    static bool GetDrawFadeEnabled();
    bool CheckFadeRadius(NiCamera * apCamera);
    static void SetMinNearDistance(int);
    static int QMinNearDistance();
    static float QFadeOutMultiplier(ENUM_LOD_MULT aeType);
    static void SetFadeOutMultiplier(ENUM_LOD_MULT aeType, float afValue);
    static const float * QFadeOutMultiplierAddr();
    static const float * QMeshLODLevel1FadeAddr();
    static const float * QMeshLODLevel2FadeAddr();
    static float QMaxFadeIncrement();
    void SetHasMovingSound(bool abVal);
    bool QHasMovingSound();
    static void AddMovingSoundCallback(NiAVObject * apObj);
    static void InitSDM();
    static void KillSDM();
    static void SetupSettings();
    static void SetApplicationDefinedFrustrumTestFunc(BSFadeNode::AppFrustrumResult (*apFn)(BSFadeNode *));
    static void SetFadeInTime(float afFadeTime);
    static void SetFadeOutTime(float afFadeTime);
    static void SetFadeInThreshold(float afFadeIn);
    static void SetFadeOutThreshold(float afFadeOut);
    static float QFadeOutThreshold();
    static float QFadeInThreshold();
    static void SetDistanceMultiplier(float afDistanceMultiplier);
    static float QFadeInTime();
    static float QFadeOutTime();
    static float QDistanceMultiplier();
    static void SetMeshLODEnabled(bool aEnabeld);
    void TurnFadeNodeOn();
    void TurnFadeNodeOff();
    bool QFadingFlag();
    static void IncFadeCounter();
    static void SetFadeCounter(int);
    static int GetFadeCounter();
    ENUM_LOD_MULT GetMultType();
    void SetLODFadingOut(bool);
    bool QLODFadingOut();
    void SetCurrentFade(float afFade);
    void SetPreviousMaxAlpha(float afMaxA);
    static void SetMeshLODLevel1Fade(float afFade, ENUM_LOD_MULT aeType);
    static void SetMeshLODLevel2Fade(float afFade, ENUM_LOD_MULT aeType);
    static float QMeshLODLevel1Fade(ENUM_LOD_MULT aeType);
    static float QMeshLODLevel2Fade(ENUM_LOD_MULT aeType);
    static void SetMeshLODFadeTime(float afTime);
    static float QMeshLODFadeBound();
    static float QMeshLODFadePercent();
    static BSFadeNode * FindParentFadeNode(NiAVObject * apObject);
    static void SetFadeDistanceOverride(float afDistance);
    static float QMeshLODFadeTime();
    void SetFadeAmount(float afLevel);
    bool QForceFadeOut() const;
    void ForceFadeOut();
    void SetNeedsLightingUpdate(bool abTF);
    bool QNeedsLightingUpdate() const;
    void SetForceNoLightingUpdate(bool abTF);
    bool QForceNoLightingUpdate() const;
    void SetMeshLODUseBoundScale(bool abTF);
    bool QMeshLODUseBoundScale() const;
    void SetMeshLODLevelChanged(bool abTF);
    bool QMeshLODLevelChanged() const;
    bool QMandatoryUpdate() const;
    void SetMandatoryUpdate(bool abVal);
    bool QFirstPersonHiRes() const;
    void SetFirstPersonHiRes(bool abVal);
    float GetFarDistanceSqr() const;
    float GetBoundRadius() const;
    float QCurrentFade() const;
    float QCurrentDecalFade() const;
    bool QFading() const;
    float QCurrentShaderLODLevel() const;
    float QPreviousShaderLODLevel() const;
    unsigned int QCurrentMeshLODLevel() const;
    bool IsMeshLODLevelChanged() const;
    unsigned int QCurrentMeshLODFadingLevel() const;
    bool IsMeshLODFading() const;
    float QMeshLODFadeAmount() const;
    int QFrameCounter() const;
    static float QFadeDistanceOverride();
    const BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator> & QGeomArray();
    const BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> & QMergedGeomBounds();
    bool AtomicUpdateGeomArray(bool abBreak);
    bool UpdateGeomArray(unsigned int aRenderObjects);
    BSShaderPropertyLightData * QLightData();
    void SetMergedGeomBoundArrayAllocSize(unsigned int aSize);
    void AddMergedGeomBound(const NiBound & aBound);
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
