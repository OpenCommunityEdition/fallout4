#pragma once
#include "bsanimation/bsanimationgraphvariablecache.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"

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
        DependentManagerSmartPtr(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & aspDependantManager, const bool abChannelsLinkedC);
        DependentManagerSmartPtr();
        bool QChannelsLinked() const;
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
    unsigned int QNumGraphs() const;
    unsigned int QActiveIndex() const;
    BSAnimationGraphVariableCache & QVariableCache() const;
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
    BSAnimationGraphVariableCache VariableCache;  // 0x88
    BSSpinLock slUpdateLock;  // 0xc8
    BSSpinLock slDependentManagerLock;  // 0xd0
    unsigned int uiActiveGraph;  // 0xd8
    unsigned int uiGenerateDepth;  // 0xdc
};
