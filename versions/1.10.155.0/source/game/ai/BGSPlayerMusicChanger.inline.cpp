// The inline functions and templates of headers that the original's compiler wrote out for BGSPlayerMusicChanger.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/bgsactorevents.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"

template void BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSActorDeathEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BGSActorDeathEvent> *const &);
template unsigned int Find<BSTEventSink<BGSActorDeathEvent> *, ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent> *, BSTEventSink<BGSActorDeathEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSActorDeathEvent> *>(BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSActorDeathEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent> *, BSTEventSink<BGSActorDeathEvent> *> const &);
template unsigned int Find<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSActorDeathEvent> *>(BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSActorDeathEvent> *const &);
template bool IsInArray<BSTEventSink<BGSActorDeathEvent> *, ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent> *, BSTEventSink<BGSActorDeathEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BGSActorDeathEvent> *>(BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSActorDeathEvent> *const &, ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent> *, BSTEventSink<BGSActorDeathEvent> *> const &);
template bool IsInArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator, BSTEventSink<BGSActorDeathEvent> *>(BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSActorDeathEvent> *const &);
template BSTEventSink<BGSActorDeathEvent> *const & BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent> *, BSTEventSink<BGSActorDeathEvent> *>::operator()(BSTEventSink<BGSActorDeathEvent> *const &, BSTEventSink<BGSActorDeathEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSActorDeathEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BGSActorDeathEvent>::RegisterSink(BSTEventSink<BGSActorDeathEvent> *);
template void BSTArray<BSTEventSink<BGSActorDeathEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
