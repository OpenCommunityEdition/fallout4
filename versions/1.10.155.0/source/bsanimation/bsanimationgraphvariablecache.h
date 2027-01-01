#pragma once
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"

class BSAnimationGraphVariableCache;
class BSFixedString;
class BSSpinLock;
class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class hkbVariableValue;
struct AnimVariableCacheInfo;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSAnimationGraphVariableCache {
    BSAnimationGraphVariableCache(const BSAnimationGraphVariableCache &);
public:
    BSAnimationGraphVariableCache(BSSpinLock & arLock, unsigned int auiCacheSize);
    ~BSAnimationGraphVariableCache();
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraphToCacheFor);
    bool GetGraphVariable(unsigned int aGraphVarId, float & arOut);
    bool GetGraphVariable(unsigned int aGraphVarId, int & arOut);
    bool GetGraphVariable(unsigned int aGraphVarId, bool & arOut);
    bool GetGraphVariable(const BSFixedString & aGraphVarId, float & arOut);
    bool GetGraphVariable(const BSFixedString & aGraphVarId, int & arOut);
    bool GetGraphVariable(const BSFixedString & aGraphVarId, bool & arOut);
private:
    BSAnimationGraphVariableCache & operator=(const BSAnimationGraphVariableCache &);
    BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCacheA;  // 0x0
    BSTArray<hkbVariableValue *, BSTArrayHeapAllocator> VariableQuickLookupA;  // 0x18
    BSSpinLock & rLock;  // 0x30
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> spGraphToCacheFor;  // 0x38
};
