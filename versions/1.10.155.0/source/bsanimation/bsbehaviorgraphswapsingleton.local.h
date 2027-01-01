#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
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

namespace `anonymous-namespace' {

struct GlobalTransitionDataQueuePolicy {
    typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> ItemType;
    static const char * QName();
};

class SubGraphEventSymbolMap : public hkbSymbolIdMap {
    SubGraphEventSymbolMap(const `anonymous-namespace'::SubGraphEventSymbolMap &);
public:
    SubGraphEventSymbolMap(const BShkbAnimationGraph &, const hkbBehaviorGraph &, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &, const hkbBehaviorGraph &);
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
private:
    `anonymous-namespace'::SubGraphEventSymbolMap & operator=(const `anonymous-namespace'::SubGraphEventSymbolMap &);
    const BShkbAnimationGraph & rAnimationGraph;  // 0x30
    const hkbBehaviorGraph & rTemplateSubGraphRoot;  // 0x38
    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> & rmSubGraphNameToEventID;  // 0x40
    const hkbBehaviorGraph & rTemplateGraphToReinterpret;  // 0x48
};

class SubGraphVariableSymbolMap : public hkbSymbolIdMap {
    SubGraphVariableSymbolMap(const `anonymous-namespace'::SubGraphVariableSymbolMap &);
public:
    SubGraphVariableSymbolMap(const BShkbAnimationGraph &, const hkbBehaviorGraph &, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &, const hkbBehaviorGraph &);
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
private:
    `anonymous-namespace'::SubGraphVariableSymbolMap & operator=(const `anonymous-namespace'::SubGraphVariableSymbolMap &);
    const BShkbAnimationGraph & rAnimationGraph;  // 0x30
    const hkbBehaviorGraph & rTemplateSubGraphRoot;  // 0x38
    const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> & rmSubGraphNameToVariableID;  // 0x40
    const hkbBehaviorGraph & rTemplateGraphToReinterpret;  // 0x48
};

class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap {
    SubGraphCharacterPropertySymbolMap(const `anonymous-namespace'::SubGraphCharacterPropertySymbolMap &);
public:
    SubGraphCharacterPropertySymbolMap(const BShkbAnimationGraph &, const hkbBehaviorGraph &, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &, const hkbBehaviorGraph &);
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
private:
    `anonymous-namespace'::SubGraphCharacterPropertySymbolMap & operator=(const `anonymous-namespace'::SubGraphCharacterPropertySymbolMap &);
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

}  // namespace `anonymous-namespace'

struct BShkbAnimationGraphSwapData {
    BShkbAnimationGraphSwapData(const BShkbAnimationGraphSwapData & arInstanceDataLock);
    BShkbAnimationGraphSwapData(BSSpinLock & arInstanceDataLock);
    BShkbAnimationGraphSwapData & operator=(const BShkbAnimationGraphSwapData &);
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;  // 0x0
    hkRefPtr<hkbStateMachine> spSwapStateMachineClone;  // 0x18
    hkRefPtr<hkbBehaviorGraph> spLocalBehavior;  // 0x20
    BSSpinLock & rInstanceDataLock;  // 0x28
};
