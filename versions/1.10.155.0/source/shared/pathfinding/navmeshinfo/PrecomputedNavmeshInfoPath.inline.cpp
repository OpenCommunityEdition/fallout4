// The inline functions and templates of headers that the original's compiler wrote out for PrecomputedNavmeshInfoPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int AddUnique<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32> &, TESObjectREFR const *const &);
template void BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::ConstructItems<BSNavmeshInfo const *const &>(unsigned int, unsigned int, BSNavmeshInfo const *const &);
template unsigned int Find<BSNavmeshInfo const *, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *>, BSScrapArrayAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo const *const &, unsigned int, ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *> const &);
template unsigned int Find<BSNavmeshInfo const *, BSScrapArrayAllocator, BSNavmeshInfo const *>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> const &, BSNavmeshInfo const *const &);
template unsigned int Find<TESObjectREFR const *, ArrayEqualFunctor<TESObjectREFR const *, TESObjectREFR const *>, BSTObjectArenaScrapAlloc, TESObjectREFR const *, 32>(BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32> const &, TESObjectREFR const *const &, ArrayEqualFunctor<TESObjectREFR const *, TESObjectREFR const *> const &);
template unsigned int Find<TESObjectREFR const *, BSTObjectArenaScrapAlloc, TESObjectREFR const *, 32>(BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32> const &, TESObjectREFR const *const &);
template TESObjectSTAT * GetFormAsTypeChecked<TESObjectSTAT>(TESForm *);
template BSScrapArray<BSNavmeshInfo const *>::BSScrapArray(unsigned int);
template BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(TESObjectREFR const **, BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template bool BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSNavmeshInfo const *const & BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESObjectREFR const *& BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSNavmeshInfo const *, BSNavmeshInfo const *>::operator()(BSNavmeshInfo const *const &, BSNavmeshInfo const *const &) const;
template bool ArrayEqualFunctor<TESObjectREFR const *, TESObjectREFR const *>::operator()(TESObjectREFR const *const &, TESObjectREFR const *const &) const;
template unsigned int BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::Add(BSNavmeshInfo const *const &);
template unsigned int BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Add(TESObjectREFR const *const &);
template unsigned int BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::AddUninitialized();
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template char const * BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template TESObjectREFR const *const * BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<TESObjectREFR const *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
