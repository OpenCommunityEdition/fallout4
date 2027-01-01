// The inline functions and templates of headers that the original's compiler wrote out for BGSCombatEvents.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSAssualtActorEvent;
class __declspec(dllexport) BGSKillActorEvent;
class __declspec(dllexport) BGSTriggerMineExplosionEvent;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/events/bgscombatevents.h"
#include "shared/events/bgsstoryeventautoregister.h"
#include "shared/events/bgsstoryeventmember.h"

template unsigned int BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::Add<BGSStoryEventMember::DATA_TYPE, char const *, char const *>(BGSStoryEventMember::DATA_TYPE, char const *, char const *);
template void BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::ConstructItems<BGSStoryEventMember::DATA_TYPE, char const *, char const *>(unsigned int, unsigned int, BGSStoryEventMember::DATA_TYPE, char const *, char const *);
template BGSStoryEventAutoRegister<BGSAssualtActorEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSKillActorEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BGSStoryEventAutoRegister<BGSTriggerMineExplosionEvent>::BGSStoryEventAutoRegister(char const *, char const *, bool);
template BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::~BSTArray();
template unsigned int BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
