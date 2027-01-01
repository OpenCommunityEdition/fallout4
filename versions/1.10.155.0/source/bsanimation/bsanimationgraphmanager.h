#pragma once
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationgraphvariablecache.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSAnimation\\BSAnimationGraphManager.h"

class BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BSFixedString;
class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class IAnimationStreamRead;
class IAnimationStreamWrite;
class NiAVObject;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AnimationGraphData { struct WeightedClipData; }

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    class DependentManagerSmartPtr : public BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1> {
    public:
        DependentManagerSmartPtr() {}

        DependentManagerSmartPtr(const BSTSmartPointer<BSAnimationGraphManager> &aspDependantManager, const bool abChannelsLinkedC)
            : BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager>, 1>(aspDependantManager) {
            SetFlag(0, abChannelsLinkedC);
        }

        bool QChannelsLinked() const { return QFlag(0); }
    };
private:
    BSAnimationGraphManager(const BSAnimationGraphManager &);
public:
    BSAnimationGraphManager(const BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> & aspAnimGraphA, int aiVariableCacheSize);
    BSAnimationGraphManager();
    virtual ~BSAnimationGraphManager();
    bool Activate();
    bool Deactivate();
    bool SetTargets(const BSScrapArray<NiAVObject *> & arNodeToAnimateA, const bool abMapBonesC);
    void Update(const BSAnimationUpdateData & arUpdateData);
    void Generate();
    bool RegisterChannels(const BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> > & aspGraphChanA);
    bool IsChannelRegistered(const BSFixedString & arChannelName) const;
    unsigned int ProcessGraphEvent(const BSFixedString & arEvt);
    void DoUpdate(const BSAnimationUpdateData &);
    bool SetActiveGraph(unsigned int auiGraphID);
    bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspGraphManager, const BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & abLinkChannelsC);
    bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspGraphManager, const bool abLinkChannelsC);
    bool IsAlreadyDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspGraphManager);
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspGraphManager, const BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arAdditionalChannelsToUnlink);
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspGraphManager);
    bool Save(IAnimationStreamWrite & arWriteTo, bool abSaveClipInfo) const;
    bool Load(IAnimationStreamRead & arReadFrom);
    bool RevertManager();
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent &, BSTEventSource<BSAnimationGraphEvent> *);
    bool SendEventToSubManagers(const BSFixedString & arEventC);
    bool QueryAnimations(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> & arAnimationsA, int aiGraphIndexToCheck) const;

    template <class Functor>
    void ForEachAnimationGraph(Functor &arFunctor) {
        AutoMemContext memContext(MC_HAVOK_BEHAVIOR, true, BS_FILE, 158);
        BSAutoLock<BSSpinLock> lock(slUpdateLock);
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < spGraphA.QSize() && eResult == BSContainer::Continue; ++i)
            eResult = arFunctor(spGraphA[i]);
    }

    template <class Functor>
    void ForEachAnimationGraph(const Functor &arFunctor) const {
        AutoMemContext memContext(MC_HAVOK_BEHAVIOR, true, BS_FILE, 171);
        BSAutoLock<BSSpinLock> lock(slUpdateLock);
        for (unsigned int i = 0; i < spGraphA.QSize(); ++i)
            arFunctor(spGraphA[i]);
    }

    template <class Functor>
    void VisitActiveGraph(const Functor &arFunctor) const {
        AutoMemContext memContext(MC_HAVOK_BEHAVIOR, true, BS_FILE, 184);
        BSAutoLock<BSSpinLock> lock(slUpdateLock);
        if (uiActiveGraph < spGraphA.QSize())
            arFunctor(spGraphA[uiActiveGraph]);
    }

    template <class Functor>
    void ForEachSubGraphManager(Functor &arFunctor) {
        AutoMemContext memContext(MC_HAVOK_BEHAVIOR, true, BS_FILE, 194);
        BSAutoLock<BSSpinLock> lock(slDependentManagerLock);
        for (DependentManagerSmartPtr curr : spSubManagersA) {
            if (curr)
                arFunctor(*curr);
        }
    }

    unsigned int QNumGraphs() const { return spGraphA.QSize(); }
    unsigned int QActiveIndex() const { return uiActiveGraph; }
    BSAnimationGraphVariableCache & QVariableCache() const { return VariableCache; }
    BSSpinLock & QUpdateLock() const;
private:
    void UpdateChannels();
    void PushBoundChannels();
    BSAnimationGraphManager & operator=(const BSAnimationGraphManager &);
public:
    static const unsigned int uiNormalExpectedAnimationGraphsInManagerSC;
    static const unsigned int uiMostAnimationGraphsInManagerSC;
private:
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spBoundChannelA;  // 0x10
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spBumpedChannelA;  // 0x28
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> spGraphA;  // 0x40
    BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;  // 0x58
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> EventQueueA;  // 0x70
    mutable BSAnimationGraphVariableCache VariableCache;  // 0x88
    mutable BSSpinLock slUpdateLock;  // 0xc8
    mutable BSSpinLock slDependentManagerLock;  // 0xd0
    unsigned int uiActiveGraph;  // 0xd8
    unsigned int uiGenerateDepth;  // 0xdc
#ifdef BETAVERSION
public:
    void ResetBoundChannels();
    const BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr> &QSubGraphManagers() const { return spSubManagersA; }
#endif
};
