#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bseventflags.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/scrapheap.h"
#include "bsmain/bscullingprocess.h"
#include "bssystem/bsjobs.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSCuller;
class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class NiCamera;
class NiFrustumPlanes;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace CullingJob { class BatchCull; class SubGroupScrapHeap; struct SubGroup; struct SubGroupAlloc; }

namespace {

class CullerArenaScrapHeap : public BSTSingletonSDM<CullerArenaScrapHeap, BSTSingletonSDMOpStaticBuffer> {
public:
    CullerArenaScrapHeap();
    void *Allocate(unsigned int);
    void Deallocate(void *);
private:
    ScrapHeap Heap;
    BSNonReentrantSpinLock Lock;
};

}  // namespace

namespace CullingJob {

class BatchCull : public BSTSingletonSDM<CullingJob::BatchCull, BSTSingletonSDMOpStaticBuffer> {
public:
    struct BatchParam {
        BatchParam();
        BSCullingGroup *pGroup;
        const NiCamera *pCustomCamera;
        const NiFrustumPlanes *pCustomClipPlanes;
        NiPointer<BSShaderAccumulator> spAccumulator;
        BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator CurrSubGroup;
        BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator EndSubGroup;
        BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator CurrP1;
        BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator EndP1;
        BSTAtomicValue<unsigned int> uiFetchP1Lock;
        bool bUseExistingVis;
        bool bFirstStageOnly;
    };
    struct CullParam {
        CullingJob::SubGroup *pSubGroup;
        BSCuller *pCuller;
        BSCullingGroup *pGroup;
        const NiCamera *pCustomCamera;
        const NiFrustumPlanes *pCustomClipPlanes;
    };
private:
    static void BatchProcessCuller(void *apData);
    static void BatchProcessNodeCuller(void *apData);
    static void BatchCullP1Arena(void *apData);
    static void BatchAccum(void *apData);
public:
    BatchCull();
    ~BatchCull();
    void BeginBatch();
    void AddGroupToBatch(BSCullingGroup *apGroup, bool abFirstStageOnly, bool abUseExistingVis, BSShaderAccumulator *apAccumulator, const NiCamera *apCustomCamera, const NiFrustumPlanes *apCustomPlanes);
    void EndBatch();
    void WaitBatch();
private:
    static const unsigned char PrioC;
    static const unsigned int NumThreadsC;
    BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator> BatchParamA;
    BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator> CullParamA;
    BSEventFlag BatchCompleteEvent;
    BSJobs::JobList BatchList;
    BSNonReentrantSpinLock SubGroupAllocLock;
};

class SubGroupScrapHeap : public BSTSingletonSDM<CullingJob::SubGroupScrapHeap, BSTSingletonSDMOpStaticBuffer> {
public:
    SubGroupScrapHeap();
    ~SubGroupScrapHeap();
    void *Allocate(unsigned int auiSize);
    void Deallocate(void *apBlock);
private:
    ScrapHeap SGScrapHeap;
    BSNonReentrantSpinLock Lock;
};

}  // namespace CullingJob
