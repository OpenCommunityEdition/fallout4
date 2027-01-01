#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class IAnimationEventDataForEachFunctor;
struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
struct ImportantEventData;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace `anonymous-namespace' {

struct BehaviorGraphSpecificData {
    BehaviorGraphSpecificData(`anonymous-namespace'::BehaviorGraphSpecificData &&);
    BehaviorGraphSpecificData();
    `anonymous-namespace'::BehaviorGraphSpecificData & operator=(`anonymous-namespace'::BehaviorGraphSpecificData &&);
    BSTArray<ImportantEventData, BSTArrayHeapAllocator> EventDataA;  // 0x0
    BSFixedString WrappedBehavior;  // 0x18
};

class BehaviorGraphSpecificDataLookupSingleton : public BSTSingletonSDM<BehaviorGraphSpecificDataLookupSingleton, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent> {
public:
    BehaviorGraphSpecificDataLookupSingleton();
    virtual ~BehaviorGraphSpecificDataLookupSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent &, BSTEventSource<AnimationDataCleanupEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent &, BSTEventSource<AnimationDataSetupEvent> *);
    bool GetClipGeneratorForEvent(const BSFixedString &, const BSFixedString &, BSFixedString &);
    bool ForEachImportantEventData(const BSFixedString &, IAnimationEventDataForEachFunctor &);
    bool GetRemappedBehaviorName(BSFixedString &);
private:
    BSTHashMap<BSFixedString, BehaviorGraphSpecificData *, BSTDefaultScatterTable> mBehaviorEventLookup;  // 0x18
};

}  // namespace `anonymous-namespace'
