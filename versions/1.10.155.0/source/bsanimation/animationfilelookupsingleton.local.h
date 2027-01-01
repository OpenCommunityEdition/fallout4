#pragma once
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BSFixedString;
class BSTArrayHeapAllocator;
struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
struct SubgraphIdentifier;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace `anonymous-namespace' {

class AnimationFileLookupSingletonHelper : public BSTSingletonSDM<AnimationFileLookupSingletonHelper, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent> {
    AnimationFileLookupSingletonHelper(const `anonymous-namespace'::AnimationFileLookupSingletonHelper &);
public:
    AnimationFileLookupSingletonHelper();
    virtual ~AnimationFileLookupSingletonHelper();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent &, BSTEventSource<AnimationDataCleanupEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent &, BSTEventSource<AnimationDataSetupEvent> *);
    bool GetProjectRootBehavior(const BSFixedString &, BSFixedString &);
    const BSTArray<BSFixedString, BSTArrayHeapAllocator> & GetBehaviorProjectFilenames(const BSFixedString &);
    const BSTArray<BSFixedString, BSTArrayHeapAllocator> & GetSubgraphFilenames(const SubgraphIdentifier &);
private:
    `anonymous-namespace'::AnimationFileLookupSingletonHelper & operator=(const `anonymous-namespace'::AnimationFileLookupSingletonHelper &);
    BSTHashMap<BSFixedString, const BSTArray<BSFixedString, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> mProjectFiles;  // 0x18
    BSTHashMap<SubgraphIdentifier, const BSTArray<BSFixedString, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> mSubgraphFiles;  // 0x48
};

}  // namespace `anonymous-namespace'
