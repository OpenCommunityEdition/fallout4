// The inline functions and templates of headers that the original's compiler wrote out for BGSImpactManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSImpactManagerDebugDatum;
class __declspec(dllexport) BGSImpactData;
class __declspec(dllexport) TESObjectARMA;
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) BGSFootstep;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "game/misc/bgsimpactmanager.h"
#include "shared/tesforms/gameplay/bgsfootstep.h"
#include "shared/tesforms/gameplay/bgsfootstepset.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/tesobjectarma.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int AddUnique<BGSFootstepSet *, BSScrapArrayAllocator>(BSTArray<BGSFootstepSet *, BSScrapArrayAllocator> &, BGSFootstepSet *const &);
template void BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::ConstructItems<BGSFootstepSet *const &>(unsigned int, unsigned int, BGSFootstepSet *const &);
template unsigned int Find<BGSFootstepSet *, ArrayEqualFunctor<BGSFootstepSet *, BGSFootstepSet *>, BSScrapArrayAllocator, BGSFootstepSet *>(BSTArray<BGSFootstepSet *, BSScrapArrayAllocator> const &, BGSFootstepSet *const &, unsigned int, ArrayEqualFunctor<BGSFootstepSet *, BGSFootstepSet *> const &);
template unsigned int Find<BGSFootstepSet *, BSScrapArrayAllocator, BGSFootstepSet *>(BSTArray<BGSFootstepSet *, BSScrapArrayAllocator> const &, BGSFootstepSet *const &);
template BSContainer::ForEachResult BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::ForEach<BGSImpactManager::IBGSImpactHarvester>(BGSImpactManager::IBGSImpactHarvester &);
template BGSImpactManager::SoundHandlePool::HandleEntry && std::move<BGSImpactManager::SoundHandlePool::HandleEntry &>(BGSImpactManager::SoundHandlePool::HandleEntry &);
template BSScrapArray<BGSFootstepSet *>::BSScrapArray<BGSFootstepSet *>();
template BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>();
template BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BGSFootstepSet *>::BSTArrayConstIterator(BGSFootstepSet *const *);
template BSTArrayConstIterator<BGSImpactManagerDebugDatum>::BSTArrayConstIterator(BGSImpactManagerDebugDatum const *);
template BSTArrayIterator<BGSFootstepSet *>::BSTArrayIterator(BGSFootstepSet **);
template BSTArrayIterator<BGSImpactManagerDebugDatum>::BSTArrayIterator(BGSImpactManagerDebugDatum *);
template BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::~BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>();
template BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::~BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BGSFootstepSet *>::~BSTArrayConstIterator<BGSFootstepSet *>();
template BSTArrayConstIterator<BGSImpactManagerDebugDatum>::~BSTArrayConstIterator<BGSImpactManagerDebugDatum>();
template BSTArrayIterator<BGSFootstepSet *>::~BSTArrayIterator<BGSFootstepSet *>();
template BSTArrayIterator<BGSImpactManagerDebugDatum>::~BSTArrayIterator<BGSImpactManagerDebugDatum>();
template struct Emit<bool (BGSImpactManager::CollisionSoundHistoryItem::*)(const BGSImpactManager::CollisionSoundHistoryItem &) const, &BGSImpactManager::CollisionSoundHistoryItem::operator==>;
template bool BSTArrayConstIterator<BGSFootstepSet *>::operator!=(BSTArrayConstIterator<BGSFootstepSet *> const &) const;
template bool BSTArrayConstIterator<BGSImpactManagerDebugDatum>::operator!=(BSTArrayConstIterator<BGSImpactManagerDebugDatum> const &) const;
template BGSFootstepSet *const & BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSImpactManagerDebugDatum & BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSImpactManager::SoundHandlePool::HandleEntry & BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSFootstepSet *& BSTArrayIterator<BGSFootstepSet *>::operator*() const;
template BGSImpactManagerDebugDatum & BSTArrayIterator<BGSImpactManagerDebugDatum>::operator*() const;
template BSTArrayIterator<BGSFootstepSet *> & BSTArrayIterator<BGSFootstepSet *>::operator++();
template BSTArrayIterator<BGSImpactManagerDebugDatum> & BSTArrayIterator<BGSImpactManagerDebugDatum>::operator++();
template bool ArrayEqualFunctor<BGSFootstepSet *, BGSFootstepSet *>::operator()(BGSFootstepSet *const &, BGSFootstepSet *const &) const;
template unsigned int BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::Add(BGSFootstepSet *const &);
template unsigned int BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::Add(BGSImpactManager::SoundHandlePool::HandleEntry &&);
template unsigned int BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BGSFootstepSet *> BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSImpactManagerDebugDatum> BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSFootstepSet *> BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BGSImpactManagerDebugDatum> BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::end();
