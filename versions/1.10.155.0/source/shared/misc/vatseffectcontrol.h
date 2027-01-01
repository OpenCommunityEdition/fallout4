#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

#undef BS_FILE
#ifdef BS_ALT_VATSEFFECTCONTROL   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\misc\\VatsEffectControl.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Shared/Misc/VatsEffectControl.h"
#endif

class BSGeometrySegmentData;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiCamera;
class NiPoint3;
class OldScreenEffectControl;
class VatsEffectTarget;
template <class T, class U> class BSTArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSGraphics { class OcclusionQuery; }

class VatsEffectTarget : public BSIntrusiveRefCounted {
public:
    enum QueryIndex {
        OCC_QUERY_TOTAL,
        OCC_QUERY_VISIBLE,
        OCC_COUNT,
    };
    struct GeometrySegmentState {
        NiPointer<BSGeometrySegmentData> spGeometrySegment;  // 0x0
        BSGeometrySegmentFlagData SavedSegmentState;  // 0x8
    };
    typedef BSTSmallArray<NiPointer<NiAVObject>, 4> TargetObjectArray;
    VatsEffectTarget(NiAVObject * apObject);
    ~VatsEffectTarget();
    void HighlightPart(const unsigned int auiPart, const unsigned int auiSubSegmentIndex);
    void HighlightPart(unsigned int auiPart) {
        if (!bPartiallyLit)
            Parts.SetAllSegmentBoneNames(BSGeometrySegmentFlagData::SegmentBoneDisabledC);
        Parts.SetSegmentBoneName(static_cast<unsigned char>(auiPart) << 16 | 0xFF00, BSGeometrySegmentFlagData::SegmentBoneDefaultC);
        bPartiallyLit = true;
    }
    void HighlightAll();
    void UnhighlightAll() {
        Parts.SetAllSegmentBoneNames(BSGeometrySegmentFlagData::SegmentBoneDisabledC);
        bPartiallyLit = false;
    }
    bool QPartLit(unsigned int auiPart) const {
        return BSGeometrySegmentFlagData::SegmentBoneDisabledC != Parts.GetSegmentBoneName(static_cast<unsigned char>(auiPart) << 16 | 0xFF00);
    }
    bool QPartiallyLit() const { return bPartiallyLit; }
    const BSGeometrySegmentFlagData &QEnabledParts() const { return Parts; }
    BSTSmallArray<NiPointer<NiAVObject>, 4> &QObjects() { return Objects; }
    void AddTargetObject(const NiPointer<NiAVObject> & aspObj);
    void SetEnabledParts(const BSGeometrySegmentFlagData &arVisData) { Parts = arVisData; }
    void SetPartiallyLit(const bool abPartiallyLit) { bPartiallyLit = abPartiallyLit; }
    BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator> &QSavedSegmentStates() { return SavedSegmentStates; }
    void CreateOcclusionQueries();
    bool QHasOcclusionQueries() const { return OcclusionQueries[0] || OcclusionQueries[1]; }
    BSGraphics::OcclusionQuery *QOcclusionQuery(VatsEffectTarget::QueryIndex aeIndex) const {
        BSASSERT(89, aeIndex < OCC_COUNT, "Index out of range");
        return OcclusionQueries[aeIndex];
    }
    void RetrieveOcclusionResults();
    unsigned int QOcclusionResult(VatsEffectTarget::QueryIndex aeIndex) {
        BSASSERT(91, aeIndex < OCC_COUNT, "Index out of range");
        return QueryResults[aeIndex];
    }
private:
    BSTSmallArray<NiPointer<NiAVObject>, 4> Objects;  // 0x8
    BSGeometrySegmentFlagData Parts;  // 0x38
    BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator> SavedSegmentStates;  // 0x70
    BSGraphics::OcclusionQuery * OcclusionQueries[2];  // 0x88
    unsigned int QueryResults[2];  // 0x98
    bool bPartiallyLit;  // 0xa0
};

class VatsEffectControl {
public:
    static void InitSDM();
    static void KillSDM();
    static void Enable(bool abDebugMode, bool abDepthTestMask);
    static void Disable(bool abClearTargets);
    static void Update();
    static bool QEnabled() { return bEffectEnabled; }
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> & aspTarget);
    static void AddOcclusionQuery(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> & aspTarget);
    static void RemoveTarget(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> & arspTarget);
    static void ClearTargets();
    static void AddEffectOccluder(const NiPointer<NiAVObject> & aspOccluder);
    static bool QHasTargets() { return Targets.QSize() > 0; }
    static bool QDepthTestMask() { return bDepthTestMask; }
    static void FindAvailableParts(BSTArray<unsigned int, BSTArrayHeapAllocator> & auiParts_out, NiAVObject * apObject);
    static void SetCustomCamera(NiCamera * apCamera);
    static void SetAlwaysRenderMask(bool abValue) { bAlwaysRenderMask = abValue; }
    static OldScreenEffectControl &QScreenEffects() { return ScreenEffects; }
    static void RenderQueriesAndMask(NiCamera * apCamera);
    static void RenderMask(NiCamera * apCamera);
    static void RenderDebugMask(NiCamera * apCamera);
    static void RequestClearMask();
private:
    static unsigned int SetupVatsFlags(VatsEffectTarget & arTarget, bool bVatsEnabled);
    static unsigned int EnableVatsSegments(VatsEffectTarget & arTarget, NiAVObject & arCurrentObject);
    static unsigned int RestoreOriginalSegments(VatsEffectTarget & arTarget);
    static BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Targets;
    static BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> OcclusionQueryTargets;
    static BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> RenderedOcclusionTargets;
    static BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> EffectOccluders;
    static NiPoint3 PreviousVATSColor;
    static bool bEffectEnabled;
    static bool bDebugModeEnabled;
    static bool bAlwaysRenderMask;
    static bool bDepthTestMask;
    static OldScreenEffectControl ScreenEffects;
};
