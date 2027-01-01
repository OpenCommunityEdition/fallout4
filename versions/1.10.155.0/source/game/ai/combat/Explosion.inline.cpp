// The inline functions and templates of headers that the original's compiler wrote out for Explosion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) NiControllerSequence;

#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/ai/actorcause.h"
#include "shared/tesforms/objects/bgsexplosion.h"

template ActorCause * BSAtomicCompareExchange<ActorCause *>(ActorCause *volatile *, ActorCause *, ActorCause *);
template ActorCause * BSAtomicCompareExchange<ActorCause *>(ActorCause *volatile *, ActorCause *, ActorCause *, BSIntToType<8>);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::ConstructItems<BSSoundHandle const &>(unsigned int, unsigned int, BSSoundHandle const &);
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hknpBodyId const &, hknpBodyId const &, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, hknpBodyId const &, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hknpBodyId const &, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hknpBodyId const &, hknpBodyId const &, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool TryAtomicUpdate<ActorCause>(BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> &, BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> const &, BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> &);
template BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>();
template BSTBTree<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>(unsigned int);
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>(unsigned int);
template BSTScrapSet<hknpBodyId>::BSTScrapSet(unsigned int);
template BSTSmallArray<BSSoundHandle, 4>::BSTSmallArray();
template BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> const &);
template BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(ActorCause *);
template BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount>::BSTSmartPointer();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<hknpBodyId>::Entry::Entry(BSTScrapSet<hknpBodyId>::Entry const &);
template BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::~BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>();
template BSTBTree<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTScrapSet<hknpBodyId>::~BSTScrapSet();
template BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template BSTScrapSet<hknpBodyId>::Entry::~Entry();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount>::operator=(ActorCause *);
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(hknpBodyId const &);
template BSTScrapSet<hknpBodyId>::Entry const & BSTScrapSet<hknpBodyId>::Entry::operator=(BSTScrapSet<hknpBodyId>::Entry const &);
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(hknpBodyId const &);
template bool BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount>::operator==(ActorCause const *) const;
template bool hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator<=(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>) const;
template BSContainer::ForEachResult BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(hknpBodyId const &, hknpBodyId const &);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(hknpBodyId const &);
template ActorCause * BSTSmartPointerGamebryoRefCount<ActorCause>::Acquire(ActorCause *);
template unsigned int BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::Add(BSSoundHandle const &);
template bool BSTScrapSet<hknpBodyId>::AddElement(hknpBodyId const &);
template unsigned int BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template ActorCause * BSTSmartPointerGamebryoRefCount<ActorCause>::CAS(ActorCause **, ActorCause *, ActorCause *);
template void BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template bool BSTScrapSet<hknpBodyId>::GetIsElement(hknpBodyId const &) const;
template ActorCause * BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount>::GetPtr() const;
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template bool BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(hknpBodyId const &) const;
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(hknpBodyId const &) const;
template hknpBodyId const & BSTScrapSet<hknpBodyId>::Entry::QKey() const;
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template hknpBodyId const & BSTScrapSet<hknpBodyId>::Entry::QValue() const;
template void BSTSmartPointerGamebryoRefCount<ActorCause>::Release(ActorCause *);
template void BSTScrapSet<hknpBodyId>::Entry::Set(hknpBodyId const &, hknpBodyId const &);
template bool BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(hknpBodyId const &, hknpBodyId const &);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<hknpBodyId>::Entry::SetValue(hknpBodyId const &);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTArrayIterator<BSSoundHandle> BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::begin();
template BSTArrayIterator<BSSoundHandle> BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::end();

#ifdef BETAVERSION
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(hknpBodyId const &, hknpBodyId const &);
#endif
