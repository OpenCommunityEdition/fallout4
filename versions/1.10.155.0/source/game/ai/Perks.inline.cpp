// The inline functions and templates of headers that the original's compiler wrote out for Perks.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) ReferenceCountedPerk;
class __declspec(dllexport) Perks;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/perks.h"
#include "game/ai/perks.local.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/tesforms/character/bgsperk.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::Add<BGSPerk *>(BGSPerk *);
template void BSTArray<PerkRankData *, BSTArrayHeapAllocator>::ConstructItems<PerkRankData *const &>(unsigned int, unsigned int, PerkRankData *const &);
template void BSTArray<BGSPerk *, BSTArrayHeapAllocator>::ConstructItems<BGSPerk *const &>(unsigned int, unsigned int, BGSPerk *const &);
template void BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::ConstructItems<BGSPerk *>(unsigned int, unsigned int, BGSPerk *);
template unsigned int Find<PerkRankData *, ArrayEqualFunctor<PerkRankData *, PerkRankData *>, BSTArrayHeapAllocator, PerkRankData *>(BSTArray<PerkRankData *, BSTArrayHeapAllocator> const &, PerkRankData *const &, unsigned int, ArrayEqualFunctor<PerkRankData *, PerkRankData *> const &);
template unsigned int Find<BGSPerk *, ArrayEqualFunctor<BGSPerk *, BGSPerk *>, BSTArrayHeapAllocator, BGSPerk *>(BSTArray<BGSPerk *, BSTArrayHeapAllocator> const &, BGSPerk *const &, unsigned int, ArrayEqualFunctor<BGSPerk *, BGSPerk *> const &);
template unsigned int Find<BGSPerk *, BSTArrayHeapAllocator, BGSPerk *>(BSTArray<BGSPerk *, BSTArrayHeapAllocator> const &, BGSPerk *const &, unsigned int);
template unsigned int Find<ReferenceCountedPerk, bool (ReferenceCountedPerk const &, BGSPerk *), BSTArrayHeapAllocator, BGSPerk *>(BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator> const &, BGSPerk *const &, unsigned int, bool (&)(ReferenceCountedPerk const &, BGSPerk *));
template BSContainer::ForEachResult BSTArray<PerkRankData *, BSTArrayHeapAllocator>::ForEach<PerkRankVisitor>(PerkRankVisitor &);
template bool IsInArray<PerkRankData *, ArrayEqualFunctor<PerkRankData *, PerkRankData *>, BSTArrayHeapAllocator, PerkRankData *>(BSTArray<PerkRankData *, BSTArrayHeapAllocator> const &, PerkRankData *const &, ArrayEqualFunctor<PerkRankData *, PerkRankData *> const &);
template bool IsInArray<PerkRankData *, BSTArrayHeapAllocator, PerkRankData *>(BSTArray<PerkRankData *, BSTArrayHeapAllocator> const &, PerkRankData *const &);
template bool BGSLoadGameBuffer::LoadFormID<BGSPerk>(BGSPerk *&);
template bool RemoveFirstEqual<PerkRankData *, ArrayEqualFunctor<PerkRankData *, PerkRankData *>, BSTArrayHeapAllocator, PerkRankData *>(BSTArray<PerkRankData *, BSTArrayHeapAllocator> &, PerkRankData *const &, ArrayEqualFunctor<PerkRankData *, PerkRankData *> const &);
template bool RemoveFirstEqual<PerkRankData *, BSTArrayHeapAllocator, PerkRankData *>(BSTArray<PerkRankData *, BSTArrayHeapAllocator> &, PerkRankData *const &);
template BSTArray<PerkRankData *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BGSPerk *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<PerkRankData *>::BSTArrayConstIterator(PerkRankData *const *);
template BSTArrayConstIterator<ReferenceCountedPerk>::BSTArrayConstIterator(ReferenceCountedPerk const *);
template BSTArrayIterator<PerkRankData *>::BSTArrayIterator(PerkRankData **);
template BSTArrayIterator<ReferenceCountedPerk>::BSTArrayIterator(ReferenceCountedPerk *);
template BSTArray<PerkRankData *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSPerk *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<PerkRankData *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<ReferenceCountedPerk>::~BSTArrayConstIterator();
template BSTArrayIterator<PerkRankData *>::~BSTArrayIterator();
template BSTArrayIterator<ReferenceCountedPerk>::~BSTArrayIterator();
template bool BSTArrayConstIterator<PerkRankData *>::operator!=(BSTArrayConstIterator<PerkRankData *> const &) const;
template bool BSTArrayConstIterator<ReferenceCountedPerk>::operator!=(BSTArrayConstIterator<ReferenceCountedPerk> const &) const;
template PerkRankData *& BSTArray<PerkRankData *, BSTArrayHeapAllocator>::operator[](unsigned int);
template PerkRankData *const & BSTArray<PerkRankData *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSPerk *& BSTArray<BGSPerk *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSPerk *const & BSTArray<BGSPerk *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ReferenceCountedPerk & BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::operator[](unsigned int);
template ReferenceCountedPerk const & BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template PerkRankData *& BSTArrayIterator<PerkRankData *>::operator*() const;
template ReferenceCountedPerk & BSTArrayIterator<ReferenceCountedPerk>::operator*() const;
template BSTArrayIterator<PerkRankData *> & BSTArrayIterator<PerkRankData *>::operator++();
template BSTArrayIterator<ReferenceCountedPerk> & BSTArrayIterator<ReferenceCountedPerk>::operator++();
template bool ArrayEqualFunctor<PerkRankData *, PerkRankData *>::operator()(PerkRankData *const &, PerkRankData *const &) const;
template bool ArrayEqualFunctor<BGSPerk *, BGSPerk *>::operator()(BGSPerk *const &, BGSPerk *const &) const;
template unsigned int BSTArray<PerkRankData *, BSTArrayHeapAllocator>::Add(PerkRankData *const &);
template unsigned int BSTArray<BGSPerk *, BSTArrayHeapAllocator>::Add(BGSPerk *const &);
template unsigned int BSTArray<PerkRankData *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSPerk *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<PerkRankData *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSPerk *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<PerkRankData *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSPerk *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<PerkRankData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSPerk *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<PerkRankData *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BGSPerk *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<PerkRankData *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSPerk *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<bool (BGSPerk::AddPerkVisitor::*)() const, &BGSPerk::AddPerkVisitor::QApplied>;
template struct Emit<PerkRankData * (BGSPerk::FindPerkInRanksVisitor::*)(), &BGSPerk::FindPerkInRanksVisitor::QResult>;
template void BSTArray<PerkRankData *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BGSPerk *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<PerkRankData *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSPerk *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<PerkRankData *> BSTArray<PerkRankData *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<ReferenceCountedPerk> BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<PerkRankData *> BSTArray<PerkRankData *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<ReferenceCountedPerk> BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, Actor * a0, BGSPerk * a1, unsigned char a2) { ::new (p) BGSPerk::AddPerkVisitor(a0, a1, a2); }
void EmitCall2(void *p, Actor * a0) { ::new (p) BGSPerk::ApplyPerksVisitor(a0); }
void EmitCall3(void *p, const BGSPerk * a0) { ::new (p) BGSPerk::FindPerkInRanksVisitor(a0); }
#pragma inline_depth()
