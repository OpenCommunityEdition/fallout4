#pragma once
#include <directxmath.h>
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSCompoundFrustum;
class BSCuller;
class BSFadeNode;
class BSGeometry;
class BSMultiBound;
class BSMultiBoundShape;
class BSOcclusionPlane;
class BSPortalGraphEntry;
class BSShaderAccumulator;
class NiAVObject;
class NiAccumulator;
class NiBound;
class NiCamera;
class NiFrustumPlanes;
class NiNode;
class NiRTTI;
class NiVisibleArray;
template <class T, class U> struct BSTDefaultScatterTable;
namespace CullingJob { struct SubGroup; struct SubGroupAlloc; }

class BSCuller {
public:
    struct GeometryFlags {
        GeometryFlags() :
            bCullResults(false),
            bAlwaysRender(false),
            bBeginGroupingAlphas(false),
            bEndGroupingAlphas(false),
            bNoSortGroupedAlphas(false) {
        }
        bool bCullResults;
        bool bAlwaysRender;
        bool bBeginGroupingAlphas;
        bool bEndGroupingAlphas;
        bool bNoSortGroupedAlphas;
    };
    BSCuller() :
        pCompoundFrustum(0), uiSize(0), bBeginGroupingAlphas(false), bEndGroupingAlphas(false), bNoSortGroupedAlphas(false),
        bIgnorePrecull(false) {}
    ~BSCuller();
    void SetClipPlanes(const DirectX::XMFLOAT4A *apPlanes) {
        for (unsigned int i = 0; i < 6; ++i)
            DirectX::XMStoreFloat4A(&kPlanes[i], DirectX::XMLoadFloat4A(&apPlanes[i]));
    }
    void SetClipPlanes(const NiFrustumPlanes &apPlanes);
    const DirectX::XMFLOAT4A *QPlanes() const;
    void SetCompoundFrustum(BSCompoundFrustum *apCompoundFrustum) { pCompoundFrustum = apCompoundFrustum; }
    int Add(NiAVObject *apObj, const NiBound &aBound, int aiCombinedStart);
    void StartGroupingAlphas(bool abNoSort) {
        bBeginGroupingAlphas = true;
        bNoSortGroupedAlphas = abNoSort;
    }
    void StopGroupingAlphas() {
        if (bBeginGroupingAlphas) {
            bBeginGroupingAlphas = false;
            bNoSortGroupedAlphas = false;
        } else {
            bEndGroupingAlphas = true;
        }
    }
    void IgnorePrecull(bool abIgnorePrecull) { bIgnorePrecull = abIgnorePrecull; }
    void Process(bool abUsePreviousResults);
    bool QVis(unsigned int auiObj) const;
    bool QBeginGroupingAlphas(unsigned int auiObj) const;
    bool QEndGroupingAlphas(unsigned int auiObj) const;
    bool QNoSortGroupedAlphas(unsigned int) const;
    NiAVObject *QObj(unsigned int auiObj) const;
    unsigned int QSize() const { return uiSize; }
    bool QIgnorePrecull() const { return bIgnorePrecull; }
    bool TestSingle(NiAVObject &aObject);
private:
    void ProcessVectorFrustum(bool abUsePreviousResults);
    void ProcessCompoundFrustum(bool abUsePreviousResults);
    bool TestBaseVisibility(const DirectX::XMFLOAT4A &aBound);
public:
    static const unsigned int CULLERSIZE;
protected:
    DirectX::XMFLOAT4A kPlanes[6];
    DirectX::XMFLOAT4A fpSphereBounds[512];
    NiAVObject *pObject[512];
    BSCuller::GeometryFlags pFlags[512];
    BSCompoundFrustum *pCompoundFrustum;
    unsigned int uiSize;
    bool bBeginGroupingAlphas;
    bool bEndGroupingAlphas;
    bool bNoSortGroupedAlphas;
    bool bIgnorePrecull;
};

namespace CullingJob {

struct SubGroupAlloc {
    static void *Allocate(unsigned int auiSize);
    static void Deallocate(void *apBlock);
};

struct SubGroup {
    typedef BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1> CullerArena;
    typedef BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator CullerIter;
    SubGroup();
    ~SubGroup();
    BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1> kP1GeomCuller;
    BSCuller *pCurP1;
};

}  // namespace CullingJob

class BSCullingGroup {
public:
    struct CullerArenaAlloc {
        static void *Allocate(unsigned int aSize);
        static void Deallocate(void *apBlock);
    };
    typedef BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1> CullerArena;
    typedef BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Iterator CullerIter;
    typedef BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16> SubGroupArena;
    typedef BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator SubGroupIter;
    static void *operator new(unsigned __int64 aiValue, void *apBuffer) { return apBuffer; }
    static void *operator new(unsigned __int64 apPtr);
    static void operator delete(void *, void *) {}
    static void operator delete(void *ptr);
    BSCullingGroup() :
        pCurN(0), pCurP1(0), pCurP2(0), pCompoundFrustum(0), pCamera(0), bUseExistingVis(false), bCallFadeNodeOnVisible(false),
        bIgnorePrecull(false) {}
    ~BSCullingGroup();
    void SetCamera(const NiCamera *apCamera);
    void SetClipPlanes(const NiFrustumPlanes &apPlanes);
    void SetCompoundFrustum(BSCompoundFrustum *apCompoundFrustum);
    void SetUseExistingVisibility(bool abReuse) { bUseExistingVis = abReuse; }
    void StartAdding(const NiCamera *apCamera);
    void Add(NiAVObject *apObj, const NiBound &aBound, const unsigned int aFlags);
    void Add(NiAVObject *apObj, const NiBound &aBound) { Add(apObj, aBound, 0); }
    void Add(NiAVObject *apObj);
    void Process(bool abFirstStageOnly);
    void AccumulatePasses(BSShaderAccumulator *apAccumulator) const;
    void Cleanup(bool abCleanP1, bool abCleanP2);
    void Reset();
    void SetCallFadeNodeOnVisible(bool abFNOV) { bCallFadeNodeOnVisible = abFNOV; }
    bool QCallFadeNodeOnVisible() const { return bCallFadeNodeOnVisible; }
    const NiCamera *QCamera() const;
    void SetIgnorePrecull(bool abIgnorePrecull) { bIgnorePrecull = abIgnorePrecull; }
    bool QIgnorePrecull() const;
    static void InitSDM();
    static void KillSDM();
protected:
    void ProcessNodeCuller(BSCuller &arNodeCuller, CullingJob::SubGroup *apSubGroup);
private:
    void AddP1Node(NiNode *apNode, CullingJob::SubGroup *apSubGroup);
    void AddP1FadeNode(BSFadeNode *apFadeNode, CullingJob::SubGroup *apSubGroup);
    void AddP1(BSGeometry *apGeom, const NiBound &aBound, bool abStartAlpha, bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup *apSubGroup);
protected:
    static const unsigned int CULLERSIZE;
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16> kP1SubGroupA;
    BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1> kNodeCuller;
    BSCuller *pCurN;
    BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1> kP1GeomCuller;
    BSCuller *pCurP1;
    BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1> kP2GeomCuller;
    BSCuller *pCurP2;
    BSCompoundFrustum *pCompoundFrustum;
    const NiCamera *pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

class BSCullingProcess : public NiCullingProcess {
public:
    enum BSCPCullingType {
        BSCP_CULL_NORMAL,
        BSCP_CULL_ALLPASS,
        BSCP_CULL_ALLFAIL,
        BSCP_CULL_IGNOREMULTIBOUNDS,
        BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE,
    };
    virtual void AppendNonAccum(NiAVObject &);
    virtual bool TestBaseVisibility(const NiBound &aBound) const;
    virtual bool TestBaseVisibility(BSOcclusionPlane &aBound);
    virtual bool TestBaseVisibility(BSMultiBound &aBound);
    virtual const NiRTTI *GetRTTI() const;
    BSCullingProcess(NiVisibleArray *apVisibleSet);
    virtual ~BSCullingProcess();
    void SetAccumulator(NiAccumulator *apAccumulator);
    const NiPointer<NiAccumulator> &GetAccumulator() const { return spAccumulator; }
    void SetCullMode(BSCullingProcess::BSCPCullingType abTF);
    BSCullingProcess::BSCPCullingType QCullMode() const { return kCullMode; }
    virtual void Process(const NiCamera *apCamera, NiAVObject *apScene, NiVisibleArray *apVisibleSet);
    virtual void Process(NiAVObject *apObject);
    void ProcessNonRecurse(const NiCamera *apCamera, NiAVObject *apScene);
    void ProcessNonRecurse(NiAVObject *apObject);
    virtual void AppendVirtual(BSGeometry &kVisible);
    void PushCullMode(BSCullingProcess::BSCPCullingType aeType);
    void PopCullMode();
    BSCompoundFrustum *QCompoundFrustum() const;
    void SetCompoundFrustum(BSCompoundFrustum *apCompoundFrustum) { pCompoundFrustum = apCompoundFrustum; }
    BSPortalGraphEntry *QPortalGraphEntry() const { return pPortalGraphEntry; }
    void SetPortalGraphEntry(BSPortalGraphEntry *apPortalGraphEntry) { pPortalGraphEntry = apPortalGraphEntry; }
    bool AddShared(NiAVObject *apObject);
    void ClearSharedMap();
    bool TestBaseVisibility(BSMultiBoundShape &aBound);
    void SetRecurseToGeometry(bool abRecurse);
    bool QRecurseToGeometry() const;
    static const NiRTTI ms_RTTI;
protected:
    static const unsigned int CULLTYPE_STACK_SIZE;
    BSTHashMap<NiAVObject *, bool, BSTDefaultScatterTable> kRoomSharedMap;
    BSPortalGraphEntry *pPortalGraphEntry;
    BSCullingProcess::BSCPCullingType kCullMode;
    BSCullingProcess::BSCPCullingType eTypeStackA[10];
    unsigned int iCTStackIndex;
    BSCompoundFrustum *pCompoundFrustum;
    NiPointer<NiAccumulator> spAccumulator;
    bool bRecurseToGeometry;
};
