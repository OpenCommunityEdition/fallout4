#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"

class UniqueBehaviorServerHelper;
class hkbBehaviorGraph;
struct LoadedBehavior;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, int U> class BSTSmallArray;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerHavokRefCount;

namespace {

struct BehaviorGraphQueuePolicy {
    typedef BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> ItemType;
    enum { iQueueSize = 64, iMemContext = MC_ANIMATION_UNIQUE_BEHAVIORS };

    static const char * QName();
};

}  // namespace

class UniqueBehaviorServerHelper : public BSTSingletonSDM<UniqueBehaviorServerHelper, BSTSingletonSDMOpStaticBuffer> {
public:
    struct BehaviorGraphData {
        BehaviorGraphData();
        unsigned int uiUseCount : 31;  // 0x0
        unsigned int bOriginalAvailable : 1;  // 0x0
    };
    UniqueBehaviorServerHelper() {}
    ~UniqueBehaviorServerHelper();
    void GetUniqueBehaviors(BSTSmallArray<LoadedBehavior, 1> & arBehaviorToMakeUniqueA);
    void ReturnBehaviors(const BSTSmallArray<LoadedBehavior, 1> & arBehaviorToReturnA);
private:
    BSSpinLock InternalsLock;  // 0x4
    BSTHashMap<hkbBehaviorGraph *, UniqueBehaviorServerHelper::BehaviorGraphData, BSTDefaultScatterTable> UniqueBehaviorMap;  // 0x10
    BSTHashMap<hkbBehaviorGraph *, hkbBehaviorGraph *, BSTDefaultScatterTable> UniqueBehaviorToOriginalMap;  // 0x40
};
