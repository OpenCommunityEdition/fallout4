// The inline functions and templates of headers that the original's compiler wrote out for BGSFootstepManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/bgsfootstepmanager.h"

template BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>();
template BSTEventSource<BGSFootstepEvent>::BSTEventSource<BGSFootstepEvent>();
template BSTSingletonSDM<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>();
template BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>();
template BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>();
template BSTSingletonSDM<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>();
template BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::~BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>();
