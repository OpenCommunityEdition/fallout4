// The inline functions and templates of headers that the original's compiler wrote out for BGSQuestObjective.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace ObjectiveState { struct __declspec(dllexport) Event; }
class __declspec(dllexport) TESQuestTarget;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) BGSQuestObjective;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsquestobjective.h"
#include "shared/tesforms/character/bgsquestobjective.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquesttarget.h"

template BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::BSTArray(BSTArray<TESQuestTarget *, BSScrapArrayAllocator> const &);
template void BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ObjectiveState::Event> *const &>(unsigned int, unsigned int, BSTEventSink<ObjectiveState::Event> *const &);
template void BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::ConstructItems<TESQuestTarget *const &>(unsigned int, unsigned int, TESQuestTarget *const &);
template void BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::ConstructItems<TESQuestTarget *const &>(unsigned int, unsigned int, TESQuestTarget *const &);
template unsigned int Find<BSTEventSink<ObjectiveState::Event> *, ArrayEqualFunctor<BSTEventSink<ObjectiveState::Event> *, BSTEventSink<ObjectiveState::Event> *>, BSTArrayHeapAllocator, BSTEventSink<ObjectiveState::Event> *>(BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ObjectiveState::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ObjectiveState::Event> *, BSTEventSink<ObjectiveState::Event> *> const &);
template unsigned int Find<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator, BSTEventSink<ObjectiveState::Event> *>(BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ObjectiveState::Event> *const &);
template unsigned int Find<TESQuestTarget *, ArrayEqualFunctor<TESQuestTarget *, TESQuestTarget *>, BSScrapArrayAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSScrapArrayAllocator> const &, TESQuestTarget *const &, unsigned int, ArrayEqualFunctor<TESQuestTarget *, TESQuestTarget *> const &);
template unsigned int Find<TESQuestTarget *, ArrayEqualFunctor<TESQuestTarget *, TESQuestTarget *>, BSTArrayHeapAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSTArrayHeapAllocator> const &, TESQuestTarget *const &, unsigned int, ArrayEqualFunctor<TESQuestTarget *, TESQuestTarget *> const &);
template unsigned int Find<TESQuestTarget *, BSScrapArrayAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSScrapArrayAllocator> const &, TESQuestTarget *const &, unsigned int);
template unsigned int Find<TESQuestTarget *, BSTArrayHeapAllocator, TESQuestTarget *>(BSTArray<TESQuestTarget *, BSTArrayHeapAllocator> const &, TESQuestTarget *const &, unsigned int);
template bool IsInArray<BSTEventSink<ObjectiveState::Event> *, ArrayEqualFunctor<BSTEventSink<ObjectiveState::Event> *, BSTEventSink<ObjectiveState::Event> *>, BSTArrayHeapAllocator, BSTEventSink<ObjectiveState::Event> *>(BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ObjectiveState::Event> *const &, ArrayEqualFunctor<BSTEventSink<ObjectiveState::Event> *, BSTEventSink<ObjectiveState::Event> *> const &);
template bool IsInArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator, BSTEventSink<ObjectiveState::Event> *>(BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<ObjectiveState::Event> *const &);
template BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<ObjectiveState::Event> *>::BSTArrayConstIterator(BSTEventSink<ObjectiveState::Event> *const *);
template BSTArrayIterator<BSTEventSink<ObjectiveState::Event> *>::BSTArrayIterator(BSTEventSink<ObjectiveState::Event> **);
template BSTEventSource<ObjectiveState::Event>::BSTEventSource();
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BGSQuestObjective **, BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<ObjectiveState::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ObjectiveState::Event> *>::~BSTArrayIterator();
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template bool BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ObjectiveState::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ObjectiveState::Event> *> const &) const;
template bool BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<ObjectiveState::Event> *const & BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESQuestTarget *const & BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESQuestTarget *const & BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESQuestTarget *const & BSTArrayConstIterator<TESQuestTarget *>::operator*() const;
template BSTEventSink<ObjectiveState::Event> *& BSTArrayIterator<BSTEventSink<ObjectiveState::Event> *>::operator*() const;
template BGSQuestObjective *& BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<TESQuestTarget *> & BSTArrayConstIterator<TESQuestTarget *>::operator++();
template BSTArrayIterator<BSTEventSink<ObjectiveState::Event> *> & BSTArrayIterator<BSTEventSink<ObjectiveState::Event> *>::operator++();
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<ObjectiveState::Event> *, BSTEventSink<ObjectiveState::Event> *>::operator()(BSTEventSink<ObjectiveState::Event> *const &, BSTEventSink<ObjectiveState::Event> *const &) const;
template bool ArrayEqualFunctor<TESQuestTarget *, TESQuestTarget *>::operator()(TESQuestTarget *const &, TESQuestTarget *const &) const;
template unsigned int BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ObjectiveState::Event> *const &);
template unsigned int BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::Add(TESQuestTarget *const &);
template unsigned int BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::Add(TESQuestTarget *const &);
template unsigned int BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ObjectiveState::Event>::Notify(ObjectiveState::Event const &);
template char const * BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BGSQuestObjective *const * BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template void BSTEventSource<ObjectiveState::Event>::RegisterSink(BSTEventSink<ObjectiveState::Event> *);
template void BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<TESQuestTarget *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTEventSource<ObjectiveState::Event>::UnregisterSink(BSTEventSink<ObjectiveState::Event> *);
template BSTArrayIterator<BSTEventSink<ObjectiveState::Event> *> BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<TESQuestTarget *> BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::begin() const;
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSTEventSink<ObjectiveState::Event> *> BSTArray<BSTEventSink<ObjectiveState::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<TESQuestTarget *> BSTArray<TESQuestTarget *, BSScrapArrayAllocator>::end() const;
template BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
