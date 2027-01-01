// The inline functions and templates of headers that the original's compiler wrote out for DoorLock.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectCELL;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/objects/doorlock.local.h"
#include "shared/tesforms/objects/teskey.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template void BGSInventoryList::ForEach<GatherKeysFunctor>(GatherKeysFunctor &) const;
template void TESObjectREFR::ForEachInventoryItem<GatherKeysFunctor>(GatherKeysFunctor &, bool) const;
template TESKey *&& std::move<TESKey *&>(TESKey *&);
template BSScrapArray<TESKey *>::BSScrapArray(unsigned int);
template BSTArray<TESKey *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESKey *, BSScrapArrayAllocator>::~BSTArray();
template TESKey *const & BSTArray<TESKey *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<TESKey *, BSScrapArrayAllocator>::Add(TESKey *&&);
template unsigned int BSTArray<TESKey *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<TESKey *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESKey *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<TESKey *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
