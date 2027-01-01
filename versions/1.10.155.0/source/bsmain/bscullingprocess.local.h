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

namespace `anonymous-namespace' {

class CullerArenaScrapHeap : public BSTSingletonSDM<CullerArenaScrapHeap, BSTSingletonSDMOpStaticBuffer> {
public:
    CullerArenaScrapHeap();
    void * Allocate(unsigned int);
    void Deallocate(void *);
private:
    ScrapHeap Heap;  // 0x8
    BSNonReentrantSpinLock Lock;  // 0x98
};

}  // namespace `anonymous-namespace'

namespace CullingJob {

class BatchCull : public BSTSingletonSDM<CullingJob::BatchCull, BSTSingletonSDMOpStaticBuffer> {
public:
    struct BatchParam {
        BatchParam();
        BSCullingGroup * pGroup;  // 0x0
        const NiCamera * pCustomCamera;  // 0x8
        const NiFrustumPlanes * pCustomClipPlanes;  // 0x10
        NiPointer<BSShaderAccumulator> spAccumulator;  // 0x18
        BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator CurrSubGroup;  // 0x20
        BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Iterator EndSubGroup;  // 0x30
        BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator CurrP1;  // 0x40
        BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Iterator EndP1;  // 0x50
        BSTAtomicValue<unsigned int> uiFetchP1Lock;  // 0x60
        bool bUseExistingVis;  // 0x64
        bool bFirstStageOnly;  // 0x65
    };
    struct CullParam {
        CullingJob::SubGroup * pSubGroup;  // 0x0
        BSCuller * pCuller;  // 0x8
        BSCullingGroup * pGroup;  // 0x10
        const NiCamera * pCustomCamera;  // 0x18
        const NiFrustumPlanes * pCustomClipPlanes;  // 0x20
    };
private:
    static void BatchProcessCuller(void * apData);
    static void BatchProcessNodeCuller(void * apData);
    static void BatchCullP1Arena(void * apData);
    static void BatchAccum(void * apData);
public:
    BatchCull();
    ~BatchCull();
    void BeginBatch();
    void AddGroupToBatch(BSCullingGroup * apGroup, bool abFirstStageOnly, bool abUseExistingVis, BSShaderAccumulator * apAccumulator, const NiCamera * apCustomCamera, const NiFrustumPlanes * apCustomPlanes);
    void EndBatch();
    void WaitBatch();
private:
    static const unsigned char PrioC;
    static const unsigned int NumThreadsC;
    BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator> BatchParamA;  // 0x8
    BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator> CullParamA;  // 0x20
    BSEventFlag BatchCompleteEvent;  // 0x38
    BSJobs::JobList BatchList;  // 0x40
    BSNonReentrantSpinLock SubGroupAllocLock;  // 0x48
};

class SubGroupScrapHeap : public BSTSingletonSDM<CullingJob::SubGroupScrapHeap, BSTSingletonSDMOpStaticBuffer> {
public:
    SubGroupScrapHeap();
    ~SubGroupScrapHeap();
    void * Allocate(unsigned int auiSize);
    void Deallocate(void * apBlock);
private:
    ScrapHeap SGScrapHeap;  // 0x8
    BSNonReentrantSpinLock Lock;  // 0x98
};

}  // namespace CullingJob
