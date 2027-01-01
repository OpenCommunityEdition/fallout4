// The inline functions and templates of headers that the original's compiler wrote out for BGSFootstepManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/bgsfootstepmanager.h"
#include "shared/fileio/tesdatahandler.h"

template BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTEventSource<BGSFootstepEvent>::BSTEventSource();
template BSTSingletonSDM<BGSFootstepManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::BSTSingletonSDMOpStaticBuffer();
template BSTArray<BSTEventSink<BGSFootstepEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTSingletonSDM<BGSFootstepManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSFootstepManager, BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSFootstepManager>::~BSTSingletonSDMOpStaticBuffer();
