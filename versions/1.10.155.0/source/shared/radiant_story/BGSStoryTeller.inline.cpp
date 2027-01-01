// The inline functions and templates of headers that the original's compiler wrote out for BGSStoryTeller.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PeriodicUpdateTimer;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) BGSRegisteredStoryEvent;
class __declspec(dllexport) TESQuest;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/events/bgsstoryevent.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/radiant_story/bgsstoryteller.local.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#ifdef BETAVERSION
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesformdef.h"
#endif

template bool operator==<unsigned int, unsigned int>(BSTTuple<unsigned int, unsigned int> const &, BSTTuple<unsigned int, unsigned int> const &);
template unsigned int AddUnique<TESQuest *, BSTArrayHeapAllocator>(BSTArray<TESQuest *, BSTArrayHeapAllocator> &, TESQuest *const &);
template void AllocateSufficient<TESQuest *, BSTArrayHeapAllocator>(BSTArray<TESQuest *, BSTArrayHeapAllocator> &, unsigned int);
template void ArrayBuildHeap<TESQuest *, int (TESQuest *const &, TESQuest *const &), BSTArrayHeapAllocator>(BSTArray<TESQuest *, BSTArrayHeapAllocator> &, unsigned int, unsigned int, int (&)(TESQuest *const &, TESQuest *const &));
template void BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::ConstructItems<BGSStoryEvent const &>(unsigned int, unsigned int, BGSStoryEvent const &);
template unsigned int Find<BSTTuple<unsigned int, unsigned int>, ArrayEqualFunctor<BSTTuple<unsigned int, unsigned int>, BSTTuple<unsigned int, unsigned int>>, BSTArrayHeapAllocator, BSTTuple<unsigned int, unsigned int>>(BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> const &, BSTTuple<unsigned int, unsigned int> const &, unsigned int, ArrayEqualFunctor<BSTTuple<unsigned int, unsigned int>, BSTTuple<unsigned int, unsigned int>> const &);
template unsigned int Find<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator, BSTTuple<unsigned int, unsigned int>>(BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> const &, BSTTuple<unsigned int, unsigned int> const &);
template void HeapSort<TESQuest *, int (TESQuest *const &, TESQuest *const &), BSTArrayHeapAllocator>(BSTArray<TESQuest *, BSTArrayHeapAllocator> &, int (&)(TESQuest *const &, TESQuest *const &));
template bool IsInArray<TESQuest *, ArrayEqualFunctor<TESQuest *, TESQuest *>, BSTArrayHeapAllocator, TESQuest *>(BSTArray<TESQuest *, BSTArrayHeapAllocator> const &, TESQuest *const &, ArrayEqualFunctor<TESQuest *, TESQuest *> const &);
template bool IsInArray<TESQuest *, BSTArrayHeapAllocator, TESQuest *>(BSTArray<TESQuest *, BSTArrayHeapAllocator> const &, TESQuest *const &);
template BSScrapArray<TESQuest *>::BSScrapArray(unsigned int);
template BSTArray<TESQuest *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<TESQuest *>::BSTArrayConstIterator(BSTArrayConstIterator<TESQuest *> const &);
template BSTArrayIterator<TESQuest *>::BSTArrayIterator(BSTArrayIterator<TESQuest *> const &);
template BSTSingletonSDM<BGSStoryTeller, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>::BSTSingletonSDMOpStaticBuffer();
template BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSink<TESQuestStageItemDoneEvent>::~BSTEventSink();
template BSTSingletonSDM<BGSStoryTeller, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BGSStoryTeller>::~BSTSingletonSDMOpStaticBuffer();
template BSTArrayIterator<TESQuest *> const & BSTArrayIterator<TESQuest *>::operator=(BSTArrayIterator<TESQuest *> const &);
template bool ArrayEqualFunctor<BSTTuple<unsigned int, unsigned int>, BSTTuple<unsigned int, unsigned int>>::operator()(BSTTuple<unsigned int, unsigned int> const &, BSTTuple<unsigned int, unsigned int> const &) const;
template unsigned int BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::Add(BGSStoryEvent const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template TESTopicInfo *const & BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template unsigned int BSTArray<TESQuest *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<TESQuest *>);
template bool BSTArray<TESQuest *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<TESQuest *, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTArray<TESTopicInfo *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<TESQuest *> BSTArray<TESQuest *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<TESQuest *>);
template BSTArrayIterator<TESQuest *> BSTArray<TESQuest *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<TESQuest *>);
template void BSTArray<TESQuest *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<TESQuest *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<TESQuest *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<TESQuest *> BSTArray<TESQuest *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESQuest *> BSTArray<TESQuest *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void TESDataHandler::ForEachFormOfType<StartUpStartUpQuestsFunctor>(ENUM_FORM_ID, StartUpStartUpQuestsFunctor &);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSStoryTeller::CompleteQuestSceneActionsforReferenceFunctor(); }
#pragma inline_depth()
