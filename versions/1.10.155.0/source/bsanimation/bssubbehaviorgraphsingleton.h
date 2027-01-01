#pragma once
#include "bsanimation/bshkbglobaltransitiondata.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/iomanagerdef.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"

class BSFixedString;
class BSSubBehaviorGraphSingleton;
class BSSubBehaviorGraphSingletonData;
class BSTArrayHeapAllocator;
class BShkbGlobalTransitionData;
class hkbAnimationBindingWithTriggers;
class hkbBehaviorGraph;
class hkbStateMachine;
struct BSTObjectArenaScrapAlloc;
struct LoadedBehavior;
struct SharedBehaviorGraphData;
struct SubgraphHandle;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerHavokRefCount;

struct SharedBehaviorGraphData {
    SharedBehaviorGraphData();
    BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount>, BSTDefaultScatterTable> AnimationBindingMap;  // 0x0
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToEventID;  // 0x30
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToVariableID;  // 0x60
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> mNameToCharacterPropertyID;  // 0x90
    hkbBehaviorGraph * pRootSubGraph;  // 0xc0
    BSTSmallArray<LoadedBehavior, 1> LoadedSubBehaviorA;  // 0xc8
    BSTHashMap<unsigned short, hkbStateMachine *, BSTDefaultScatterTable> StateMachineTemplateMap;  // 0xe0
    BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> spGlobalTransitionData;  // 0x110
};

class BSSubBehaviorGraphSingleton : public BSTSingletonSDM<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer> {
    BSSubBehaviorGraphSingleton(const BSSubBehaviorGraphSingleton &);
public:
    BSSubBehaviorGraphSingleton();
    ~BSSubBehaviorGraphSingleton();
    static void InitSDM();
    static void KillSDM();
    bool LoadSubGraph(const BSFixedString & arGraphFilenameC, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAnimationPathAC, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAddtionalFileToRequestAC, const IO_TASK_PRIORITY & arePriorityC, SubgraphHandle & arHandle);
    void RemoveSubGraph(const SubgraphHandle & arHandleC);
    const SharedBehaviorGraphData * GetDataIfLoaded(const SubgraphHandle & arHandleC, const IO_TASK_PRIORITY & arePriorityC) const;
private:
    BSSubBehaviorGraphSingleton & operator=(const BSSubBehaviorGraphSingleton &);
    BSTHashMap<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData>, BSTDefaultScatterTable> SubBehaviorMap;  // 0x8
    BSTArray<unsigned char, BSTArrayHeapAllocator> SubBehaviorIDSetA;  // 0x38
    BSSpinLock InternalsLock;  // 0x50
};
