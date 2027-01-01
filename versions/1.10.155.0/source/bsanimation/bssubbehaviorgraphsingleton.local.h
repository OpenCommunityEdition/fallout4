#pragma once
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubbehaviorgraphsingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSAnimationDBData;
class BSFixedString;
class BSSubBehaviorGraphSingletonData;
class BSTArrayHeapAllocator;
class QueuedFile;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class NiPointer;
namespace BSResource { template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace BShkbHkxDB { struct DBTraits; }

namespace {

class QueuedSubBehaviorHandles : public BShkbHkxDB::QueuedHandles {
public:
    QueuedSubBehaviorHandles(IO_TASK_PRIORITY, QueuedFile *);
    void SetBSSubBehaviorGraphSingletonData(BSSubBehaviorGraphSingletonData &);
private:
    void ClearBSSubBehaviorGraphSingletonData();
    virtual void DoOnCanceled();
    virtual void DoClearHandles();
    virtual void DoOnCollectionFinished();
    NiPointer<BSSubBehaviorGraphSingletonData> spBSSubBehaviorGraphSingletonData;  // 0xe0
};

}  // namespace

class BSSubBehaviorGraphSingletonData : public IOTask {
    BSSubBehaviorGraphSingletonData(const BSSubBehaviorGraphSingletonData &);
public:
    BSSubBehaviorGraphSingletonData(const IO_TASK_PRIORITY aePriorityC, const BSFixedString & arSubRootBehaviorC, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAnimationPathAC, unsigned char aucID, const SubgraphIdentifier & arIdentifierC);
    virtual ~BSSubBehaviorGraphSingletonData();
    void RequestAdditionalFiles(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAddtionalFileToRequestAC);
    void CancelSingletonDataTask();
    virtual void Cancel(BS_TASK_STATE, void *);
    void OnLoadFinished();
    bool QFinishedLoading() const { return bFinishedLoading; }
    bool QSearchLoadedBehaviors() const { return !bFoundSubgraphFilenames; }
private:
    virtual void Run();
    virtual void Finish();
    BSSubBehaviorGraphSingletonData & operator=(const BSSubBehaviorGraphSingletonData &);
public:
    SharedBehaviorGraphData SharedData;  // 0x40
    NiPointer<QueuedSubBehaviorHandles> spSubBehaviorHandles;  // 0x158
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA;  // 0x160
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;  // 0x178
    const BSFixedString GraphNameC;  // 0x190
    const SubgraphIdentifier IdentifierC;  // 0x198
    unsigned short usUseCount;  // 0x1a0
    unsigned char ucID;  // 0x1a2
private:
    bool bFinishedLoading;  // 0x1a3
    bool bFoundSubgraphFilenames;  // 0x1a4
};

namespace {

struct BSSubBehaviorGraphSingletonDataQueuePolicy {
    typedef NiPointer<BSSubBehaviorGraphSingletonData> ItemType;
    enum { iQueueSize = 64, iMemContext = MC_HAVOK_BEHAVIOR };

    static const char * QName();
};

}  // namespace

class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask : public IOTask {
public:
    BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask(NiPointer<BSSubBehaviorGraphSingletonData> & aspDataToDelete);
    virtual ~BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask();
private:
    virtual void Finish();
    NiPointer<BSSubBehaviorGraphSingletonData> spDataToDelete;  // 0x40
};

namespace {

struct LoadAppropriateDataFunctor {
private:
    LoadAppropriateDataFunctor(const LoadAppropriateDataFunctor &);
public:
    LoadAppropriateDataFunctor(BSSubBehaviorGraphSingletonData &, BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > &);
    bool QQueuedSomething() const { return bQueuedSomething; }
private:
    LoadAppropriateDataFunctor & operator=(const LoadAppropriateDataFunctor &);
    BSSubBehaviorGraphSingletonData & rData;  // 0x0
    BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles> & rAutoQueue;  // 0x8
    bool bQueuedSomething;  // 0x10
};

}  // namespace
