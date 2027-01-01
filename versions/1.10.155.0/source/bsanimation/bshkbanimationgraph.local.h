#pragma once
#include "bsanimation/bsanimationgraph.h"
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkiworldsteplistener.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/sharedenums.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class BShkNonTransformController;
class IAnimationStreamRead;
class IAnimationStreamWrite;
class NiAVObject;
class NonTransControllerSyncFunctor;
class hkStringBuf;
class hkaSkeleton;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbGeneratorOutput;
class hkbNode;
struct BSTObjectArenaScrapAlloc;
struct hkTaskGraph;
template <class T, class U, int V> class BSTObjectArena;
template <class T, template <class> class HashPolicy> class BSTSet;
template <class T, class U> struct BSTTuple;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BShkbAnimationGraphInternal { struct PublishChannelsFunctor; }

namespace {

class BShkbAutoScrapTracks {
    BShkbAutoScrapTracks(const BShkbAutoScrapTracks &);
public:
    BShkbAutoScrapTracks(const hkbCharacter &, const hkbBehaviorGraph &, void *);
    ~BShkbAutoScrapTracks();
    hkbGeneratorOutput::Tracks * QTracks() const { return pScrapTracks; }
private:
    BShkbAutoScrapTracks & operator=(const BShkbAutoScrapTracks &);
    hkbGeneratorOutput::Tracks * pScrapTracks;  // 0x0
    bool bBorrowedMemory;  // 0x8
};

class hkBSFinishGraphPhysicsUpdateTask : public hkTask {
public:

    hkBSFinishGraphPhysicsUpdateTask(BShkbAnimationGraph &apAnimGraph, BShkbAnimationGraph::DeferredMove &apDeferredMoveOut)
        : pAnimGraph(&apAnimGraph), pDeferredMoveOut(&apDeferredMoveOut) {}

    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
private:
    BShkbAnimationGraph * pAnimGraph;  // 0x10
    BShkbAnimationGraph::DeferredMove * pDeferredMoveOut;  // 0x18
};

struct GraphPhysicsStepListener : public bhkIWorldStepListener {
    GraphPhysicsStepListener();
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
    virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
    virtual void AfterWholePhysicsUpdate_FinishImpl();
    void AddGraphToUpdate(BShkbAnimationGraph *);
private:
    static const unsigned int uiBufferSizeC;
    unsigned int uiCurrIndex;  // 0x10
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> GraphsToUpdateA[30];  // 0x18
    BSTArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> GraphOverflowA;  // 0x108
    BSSpinLock AddGraphLock;  // 0x120
    BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator> DeferredMovesA;  // 0x128
};

class SynchronizedClipNameVisitor : public BSAnimGraphVisit::BShkbVisitor {
public:
    SynchronizedClipNameVisitor(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &, int);
private:
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *);
    BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> & rEventNameSet;  // 0x18
};

}  // namespace

namespace BShkbAnimationGraphInternal {

struct PublishChannelsFunctor {
private:
    PublishChannelsFunctor(const BShkbAnimationGraphInternal::PublishChannelsFunctor & arChannelsA);
public:
    PublishChannelsFunctor(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arChannelsA) : rChannelsA(arChannelsA) {}
    ~PublishChannelsFunctor();
    BSContainer::ForEachResult operator()(const BSFixedString &, int) const;
private:
    const BShkbAnimationGraphInternal::PublishChannelsFunctor & operator=(const BShkbAnimationGraphInternal::PublishChannelsFunctor &);
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & rChannelsA;  // 0x0
};

}  // namespace BShkbAnimationGraphInternal

namespace {

struct iStateReverseSortingFunctor {
    int operator()(const BSTTuple<int, BShkbAnimationGraph::PushediStateInfo> &, const BSTTuple<int, BShkbAnimationGraph::PushediStateInfo> &) const;
};

struct iStateComparison {
    bool operator()(const BSTTuple<int, BShkbAnimationGraph::PushediStateInfo> &, const BSTTuple<int, BShkbAnimationGraph::PushediStateInfo> &) const;
};

struct SaveVariablesFunctor {
private:
    SaveVariablesFunctor(const SaveVariablesFunctor &);
public:

    SaveVariablesFunctor(hkbBehaviorGraph &arhkbBehaviorGraph, IAnimationStreamWrite &arWriteTo)
        : rhkbBehaviorGraph(arhkbBehaviorGraph), rWriteTo(arWriteTo) {}

    ~SaveVariablesFunctor();
    BSContainer::ForEachResult operator()(const BSFixedString &, int) const;
private:
    SaveVariablesFunctor & operator=(const SaveVariablesFunctor &);
    hkbBehaviorGraph & rhkbBehaviorGraph;  // 0x0
    IAnimationStreamWrite & rWriteTo;  // 0x8
};

}  // namespace

class NonTransControllerSyncFunctor {
public:
    NonTransControllerSyncFunctor(hkbGeneratorOutput &arOutput) : rOutput(arOutput) {}
    BSContainer::ForEachResult operator()(BShkNonTransformController * apController);
protected:
    NonTransControllerSyncFunctor & operator=(const NonTransControllerSyncFunctor &);
    hkbGeneratorOutput & rOutput;  // 0x0
};

class NonTransControllerTargetFinder {
public:
    NonTransControllerTargetFinder(hkRefPtr<const hkaSkeleton> apSkeleton, NiAVObject * apRoot);
    BSContainer::ForEachResult operator()(BShkNonTransformController * apController);
protected:
    hkRefPtr<const hkaSkeleton> pSkeleton;  // 0x0
    NiAVObject * pRoot;  // 0x8
    unsigned int uiFloatSlots;  // 0x10
};

namespace {

class BShkbAnimationGraphLoadScrapper : public BSAnimationGraphLoadScrapper {
    virtual void ScrapLoadDataImpl(IAnimationStreamRead &) const;
};

struct CachedBodyInitData {
    hkTransformf Transf;  // 0x0
    hkVector4f LinVel;  // 0x40
    hkVector4f AngVel;  // 0x50
};

}  // namespace
