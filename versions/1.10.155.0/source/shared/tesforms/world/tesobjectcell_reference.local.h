#pragma once
#include <memory>
#include "bscore/bscoretypes.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectcell.h"

class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class NiNode;
class TESObjectREFR;
struct BSTObjectArenaHeapAlloc;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSJobs { class JobList; }

namespace `anonymous-namespace' {

struct UpdateAllDecalsRefFunctor : public TESObjectCELL::IDecalRefFunctor {
    virtual BSContainer::ForEachResult operator()(TESObjectREFR *) const;
};

struct ApplyAllDecalsRefFunctor : public TESObjectCELL::IDecalRefFunctor {
    virtual BSContainer::ForEachResult operator()(TESObjectREFR *) const;
};

class BSChildLockExtra : public NiExtraData {
public:
    class AutoLock {
        AutoLock();
    public:
        AutoLock(NiNode &);
        ~AutoLock();
    private:
        `anonymous-namespace'::BSChildLockExtra * pLock;  // 0x0
    };
    BSChildLockExtra();
    virtual ~BSChildLockExtra();
private:
    BSSpinLock Lock;  // 0x18
};

class QueuedAttachData {
public:
    QueuedAttachData(TESObjectREFR &, const bool);
    void Clear() const;
    bool QRefMatches(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &) const;
    void PerformAttach(const NiPointer<NiNode> &, void (*)(TESObjectREFR &, NiNode *, bool)) const;
private:
    bool VerifyChildHasNotMoved() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hChildRef;  // 0x0
    bool RunMultiboundTest;  // 0x4
};

class QueuedNodeAttaches {
    QueuedNodeAttaches(const `anonymous-namespace'::QueuedNodeAttaches &);
public:
    QueuedNodeAttaches(const NiPointer<NiNode> &);
    void QParent(NiPointer<NiNode> &) const;
    void SetAttachFunc(void (*)(TESObjectREFR &, NiNode *, bool));
    void QueueAttach(TESObjectREFR &, bool);
    void UnqueueAttach(TESObjectREFR &);
    void PerformAttaches() const;
private:
    `anonymous-namespace'::QueuedNodeAttaches & operator=(const `anonymous-namespace'::QueuedNodeAttaches &);
    static bool FindAttachData(const `anonymous-namespace'::QueuedAttachData &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &);
    const NiPointer<NiNode> spParentNode;  // 0x0
    void (*pAttachFunc)(TESObjectREFR &, NiNode *, bool);  // 0x8
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128> ChildrenToAttach;  // 0x10
};

class QueuedCellAttachManager : public BSTSingletonSDM<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer> {
    QueuedCellAttachManager(const `anonymous-namespace'::QueuedCellAttachManager &);
public:
    QueuedCellAttachManager();
    void Clear();
    void QueueAttach(const NiPointer<NiNode> &, TESObjectREFR &, const bool);
    void UnqueueAttach(TESObjectREFR &, NiPointer<NiNode> &);
    void UnqueueAttach(TESObjectREFR &);
    bool DispatchToJobs(void (*)(TESObjectREFR &, NiNode *, bool), BSJobs::JobList &);
    void PerformAttaches(void (*)(TESObjectREFR &, NiNode *, bool));
private:
    `anonymous-namespace'::QueuedCellAttachManager & operator=(const `anonymous-namespace'::QueuedCellAttachManager &);
    void ClearImpl();
    void QueueAttachImpl(const NiPointer<NiNode> &, TESObjectREFR &, const bool);
    void UnqueueAttachImpl(TESObjectREFR &, NiPointer<NiNode> &);
    static bool FindAttachList(const std::unique_ptr<QueuedNodeAttaches, std::default_delete<QueuedNodeAttaches> > &, const NiPointer<NiNode> &);
    static void RunCellAttachJob(void *);
    BSTArray<std::unique_ptr<QueuedNodeAttaches, std::default_delete<QueuedNodeAttaches> >, BSTArrayHeapAllocator> QueuedAttaches;  // 0x8
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int, BSTDefaultScatterTable> QueuedReferenceMap;  // 0x20
    BSNonReentrantSpinLock DataLock;  // 0x50
};

struct FindUserControlledClipGenerator {
    FindUserControlledClipGenerator(const `anonymous-namespace'::FindUserControlledClipGenerator &);
    FindUserControlledClipGenerator();
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
    `anonymous-namespace'::FindUserControlledClipGenerator & operator=(const `anonymous-namespace'::FindUserControlledClipGenerator &);
    bool bHasUserControlledGenerator;  // 0x0
};

enum LoadedRefArrayRefOp {
    ADD_ANIM_REF,
    REMOVE_ANIM_REF,
    ADD_MOVING_REF,
    REMOVE_MOVING_REF,
};

}  // namespace `anonymous-namespace'
