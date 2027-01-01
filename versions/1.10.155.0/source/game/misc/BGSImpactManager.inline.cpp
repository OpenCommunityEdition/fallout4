// The inline functions and templates of headers that the original's compiler wrote out for BGSImpactManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BGSImpactManagerDebugDatum;
class __declspec(dllexport) BGSImpactData;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) TESObjectARMA;
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) BGSFootstep;

#include <new>
#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstlist.h"
#include "bscore/bstlistalg.inl"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/playercharacter.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/bgsimpactmanager.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/bipedanim.h"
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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template unsigned int AddUnique<BGSFootstepSet *, BSScrapArrayAllocator>(BSTArray<BGSFootstepSet *, BSScrapArrayAllocator> &, BGSFootstepSet *const &);
template void BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::ConstructItems<BGSFootstepSet *const &>(unsigned int, unsigned int, BGSFootstepSet *const &);
template unsigned int Find<BGSFootstepSet *, ArrayEqualFunctor<BGSFootstepSet *, BGSFootstepSet *>, BSScrapArrayAllocator, BGSFootstepSet *>(BSTArray<BGSFootstepSet *, BSScrapArrayAllocator> const &, BGSFootstepSet *const &, unsigned int, ArrayEqualFunctor<BGSFootstepSet *, BGSFootstepSet *> const &);
template unsigned int Find<BGSFootstepSet *, BSScrapArrayAllocator, BGSFootstepSet *>(BSTArray<BGSFootstepSet *, BSScrapArrayAllocator> const &, BGSFootstepSet *const &);
template BSContainer::ForEachResult BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::ForEach<BGSImpactManager::IBGSImpactHarvester>(BGSImpactManager::IBGSImpactHarvester &);
template BGSImpactManager::SoundHandlePool::HandleEntry && std::move<BGSImpactManager::SoundHandlePool::HandleEntry &>(BGSImpactManager::SoundHandlePool::HandleEntry &);
template BSScrapArray<BGSFootstepSet *>::BSScrapArray();
template BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BGSFootstepSet *>::BSTArrayConstIterator(BGSFootstepSet *const *);
template BSTArrayConstIterator<BGSImpactManagerDebugDatum>::BSTArrayConstIterator(BGSImpactManagerDebugDatum const *);
template BSTArrayIterator<BGSFootstepSet *>::BSTArrayIterator(BGSFootstepSet **);
template BSTArrayIterator<BGSImpactManagerDebugDatum>::BSTArrayIterator(BGSImpactManagerDebugDatum *);
template BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem>::BSTListConstIterator(BSTListNode<BGSImpactManager::CollisionSoundHistoryItem> *);
template BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem>::BSTListConstIterator(BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem> const &);
template BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem>::BSTListIterator(BSTListNode<BGSImpactManager::CollisionSoundHistoryItem> *);
template BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem>::BSTListIterator(BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem> const &);
template BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSFootstepSet *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSImpactManagerDebugDatum>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSFootstepSet *>::~BSTArrayIterator();
template BSTArrayIterator<BGSImpactManagerDebugDatum>::~BSTArrayIterator();
template BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem>::~BSTListConstIterator();
template BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem>::~BSTListIterator();
template BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem> const & BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem>::operator=(BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem> const &);
template BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem> const & BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem>::operator=(BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem> const &);
template bool BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem>::operator==(BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem> const &) const;
template struct Emit<bool (BGSImpactManager::CollisionSoundHistoryItem::*)(const BGSImpactManager::CollisionSoundHistoryItem &) const, &BGSImpactManager::CollisionSoundHistoryItem::operator==>;
template bool BSTArrayConstIterator<BGSFootstepSet *>::operator!=(BSTArrayConstIterator<BGSFootstepSet *> const &) const;
template bool BSTArrayConstIterator<BGSImpactManagerDebugDatum>::operator!=(BSTArrayConstIterator<BGSImpactManagerDebugDatum> const &) const;
template bool BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem>::operator!=(BSTListConstIterator<BGSImpactManager::CollisionSoundHistoryItem> const &) const;
template BGSFootstepSet *const & BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSImpactManagerDebugDatum & BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSImpactManager::SoundHandlePool::HandleEntry & BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSImpactManager::CollisionSoundHistoryItem * BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem>::operator->() const;
template BGSFootstepSet *& BSTArrayIterator<BGSFootstepSet *>::operator*() const;
template BGSImpactManagerDebugDatum & BSTArrayIterator<BGSImpactManagerDebugDatum>::operator*() const;
template BGSImpactManager::CollisionSoundHistoryItem & BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem>::operator*() const;
template BSTArrayIterator<BGSFootstepSet *> & BSTArrayIterator<BGSFootstepSet *>::operator++();
template BSTArrayIterator<BGSImpactManagerDebugDatum> & BSTArrayIterator<BGSImpactManagerDebugDatum>::operator++();
template BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem> & BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem>::operator++();
template bool ArrayEqualFunctor<BGSFootstepSet *, BGSFootstepSet *>::operator()(BGSFootstepSet *const &, BGSFootstepSet *const &) const;
template bool ListEqualFunctor<BGSImpactManager::CollisionSoundHistoryItem, BGSImpactManager::CollisionSoundHistoryItem>::operator()(BGSImpactManager::CollisionSoundHistoryItem const &, BGSImpactManager::CollisionSoundHistoryItem const &) const;
template unsigned int BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::Add(BGSFootstepSet *const &);
template unsigned int BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::Add(BGSImpactManager::SoundHandlePool::HandleEntry &&);
template void BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::AddBack(BSTListNode<BGSImpactManager::CollisionSoundHistoryItem> *);
template unsigned int BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::AddUninitialized();
template BSTListNode<BGSImpactManager::CollisionSoundHistoryItem> * BSTListHeapAllocator<BGSImpactManager::CollisionSoundHistoryItem>::Allocate();
template BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem> BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::Begin();
template void BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTListNode<BGSImpactManager::CollisionSoundHistoryItem>::ConstructT(BGSImpactManager::CollisionSoundHistoryItem const &);
template bool BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::CreateList();
template BSTListNode<BGSImpactManager::CollisionSoundHistoryItem> * BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::CreateNode(BGSImpactManager::CollisionSoundHistoryItem const &);
template void BSTListHeapAllocator<BGSImpactManager::CollisionSoundHistoryItem>::Deallocate(BSTListNode<BGSImpactManager::CollisionSoundHistoryItem> *);
template void BSTListNode<BGSImpactManager::CollisionSoundHistoryItem>::DestroyT();
template void BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem> BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::End();
template bool BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template struct Emit<const NiPoint3A & (HitData::*)() const, &HitData::QHitLocation>;
template void BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::Remove(BSTListNode<BGSImpactManager::CollisionSoundHistoryItem> *);
template BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem> BSTList<BGSImpactManager::CollisionSoundHistoryItem, ::BSTListHeapAllocator>::RemoveAt(BSTListIterator<BGSImpactManager::CollisionSoundHistoryItem>);
template bool BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BGSFootstepSet *> BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSImpactManagerDebugDatum> BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSFootstepSet *> BSTArray<BGSFootstepSet *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BGSImpactManagerDebugDatum> BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned int a0, unsigned int a1, unsigned __int64 a2) { ::new (p) BGSImpactManager::CollisionSoundHistoryItem(a0, a1, a2); }
void EmitCall2(void *p) { ::new (p) BGSImpactManager::SoundHandlePool::HandleEntry(); }
#pragma inline_depth()
