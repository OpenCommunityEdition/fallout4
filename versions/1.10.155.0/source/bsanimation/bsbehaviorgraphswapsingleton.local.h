#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/types/hkrefptr.h"

class BSFixedString;
class BSSpinLock;
class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class hkbBehaviorGraph;
class hkbStateMachine;
struct BShkbAnimationGraphSwapData;
struct SharedBehaviorGraphData;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class hkRefPtr;

namespace {

struct GlobalTransitionDataQueuePolicy {
    typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> ItemType;
    enum { iQueueSize = 64, iMemContext = MC_HAVOK_BEHAVIOR };

    static const char * QName();
};

class SubGraphEventSymbolMap : public hkbSymbolIdMap {
    SubGraphEventSymbolMap(const SubGraphEventSymbolMap &);
public:

    SubGraphEventSymbolMap(const BShkbAnimationGraph &arAnimationGraph, const hkbBehaviorGraph &arTemplateSubGraphRoot, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &armSubGraphNameToEventID, const hkbBehaviorGraph &arTemplateGraphToReinterpret)
        : rAnimationGraph(arAnimationGraph), rTemplateSubGraphRoot(arTemplateSubGraphRoot),
          rmSubGraphNameToEventID(armSubGraphNameToEventID), rTemplateGraphToReinterpret(arTemplateGraphToReinterpret) {}

    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
private:
    SubGraphEventSymbolMap & operator=(const SubGraphEventSymbolMap &);
    const BShkbAnimationGraph & rAnimationGraph;  // 0x30
    const hkbBehaviorGraph & rTemplateSubGraphRoot;  // 0x38
    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> & rmSubGraphNameToEventID;  // 0x40
    const hkbBehaviorGraph & rTemplateGraphToReinterpret;  // 0x48
};

class SubGraphVariableSymbolMap : public hkbSymbolIdMap {
    SubGraphVariableSymbolMap(const SubGraphVariableSymbolMap &);
public:

    SubGraphVariableSymbolMap(const BShkbAnimationGraph &arAnimationGraph, const hkbBehaviorGraph &arTemplateSubGraphRoot, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &armSubGraphNameToVariableID, const hkbBehaviorGraph &arTemplateGraphToReinterpret)
        : rAnimationGraph(arAnimationGraph), rTemplateSubGraphRoot(arTemplateSubGraphRoot),
          rmSubGraphNameToVariableID(armSubGraphNameToVariableID), rTemplateGraphToReinterpret(arTemplateGraphToReinterpret) {}

    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
private:
    SubGraphVariableSymbolMap & operator=(const SubGraphVariableSymbolMap &);
    const BShkbAnimationGraph & rAnimationGraph;  // 0x30
    const hkbBehaviorGraph & rTemplateSubGraphRoot;  // 0x38
    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> & rmSubGraphNameToVariableID;  // 0x40
    const hkbBehaviorGraph & rTemplateGraphToReinterpret;  // 0x48
};

class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap {
    SubGraphCharacterPropertySymbolMap(const SubGraphCharacterPropertySymbolMap &);
public:

    SubGraphCharacterPropertySymbolMap(const BShkbAnimationGraph &arAnimationGraph, const hkbBehaviorGraph &arTemplateSubGraphRoot, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &armSubGraphNameToCharacterPropertyID, const hkbBehaviorGraph &arTemplateGraphToReinterpret)
        : rAnimationGraph(arAnimationGraph), rTemplateSubGraphRoot(arTemplateSubGraphRoot),
          rmSubGraphNameToCharacterPropertyID(armSubGraphNameToCharacterPropertyID),
          rTemplateGraphToReinterpret(arTemplateGraphToReinterpret) {}

    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
private:
    SubGraphCharacterPropertySymbolMap & operator=(const SubGraphCharacterPropertySymbolMap &);
    const BShkbAnimationGraph & rAnimationGraph;  // 0x30
    const hkbBehaviorGraph & rTemplateSubGraphRoot;  // 0x38
    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> & rmSubGraphNameToCharacterPropertyID;  // 0x40
    const hkbBehaviorGraph & rTemplateGraphToReinterpret;  // 0x48
};

struct SymbolMapCollection {
    hkRefPtr<SubGraphEventSymbolMap> spEventSymbolMap;  // 0x0
    hkRefPtr<SubGraphVariableSymbolMap> spVariableSymbolMap;  // 0x8
    hkRefPtr<SubGraphCharacterPropertySymbolMap> spCharacterPropertySymbolMap;  // 0x10
};

struct BehaviorGraphSwapData {
    BehaviorGraphSwapData(const SubgraphHandle &);
    ~BehaviorGraphSwapData();
    bool QInUse() const;
    void Clear();
    SubgraphHandle SubgraphHandle;  // 0x0
    const SharedBehaviorGraphData * pSharedData;  // 0x8
    BSTSmallArray<BSTTuple<const hkbBehaviorGraph *, SymbolMapCollection>, 1> SymbolMapA;  // 0x10
    unsigned char ucUseCount;  // 0x40
    bool bWaitingForRemove;  // 0x41
};

enum RemoveReturnValueFlags {
    FLAG_NO_CHANGE,
    FLAG_CLONE_UPDATED,
    FLAG_SWAP_DATA_ARRAY_CHANGED,
};

}  // namespace

struct BShkbAnimationGraphSwapData {
    BShkbAnimationGraphSwapData(const BShkbAnimationGraphSwapData & arInstanceDataLock);
    BShkbAnimationGraphSwapData(BSSpinLock &arInstanceDataLock) : rInstanceDataLock(arInstanceDataLock) {}
    BShkbAnimationGraphSwapData & operator=(const BShkbAnimationGraphSwapData &);
#ifdef BETAVERSION
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
#else
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;  // 0x0
#endif
    hkRefPtr<hkbStateMachine> spSwapStateMachineClone;  // 0x18
    hkRefPtr<hkbBehaviorGraph> spLocalBehavior;  // 0x20
    BSSpinLock & rInstanceDataLock;  // 0x28
};
