// The inline functions and templates of headers that the original's compiler wrote out for BSRagdollContactListenerModifierInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkResult;
class __declspec(dllexport) hkSimdFloat32;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkphysicssystem.h"
#include "game/ai/animation/bsragdollcontactlistenermodifierinterface.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsragdollcontactlistenermodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

template unsigned int BSCRC32::CRC<NiPointer<bhkPhysicsSystem>>(NiPointer<bhkPhysicsSystem> const &, unsigned int);
template unsigned int BSCRC32::CRC<NiPointer<bhkPhysicsSystem>>(NiPointer<bhkPhysicsSystem> const &, unsigned int, BSIntToType<8>);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::GetAt<NiPointer<bhkPhysicsSystem>>(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> const *, unsigned int, NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> &) const;
template bool BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, bhkPhysicsSystem *const &, bhkPhysicsSystem *const &, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template unsigned int * hkMemoryAllocator::_bufAlloc<unsigned int>(int &);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<1760> *);
template BSTBTree<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>(unsigned int);
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>(unsigned int);
template BSTScatterTable<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>();
template BSTScrapSet<bhkPhysicsSystem *>::BSTScrapSet(unsigned int);
template BSTSet<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>::BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>(NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &);
template BSTSingletonSDM<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>::BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>();
template BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArrayHeapAllocator<1760>::BSTSmallArrayHeapAllocator();
template NiPointer<bhkPhysicsSystem>::NiPointer(NiPointer<bhkPhysicsSystem> const &);
template NiPointer<bhkPhysicsSystem>::NiPointer(bhkPhysicsSystem *);
template NiPointer<bhkPhysicsSystem>::NiPointer();
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template hkArrayBase<unsigned int>::hkArrayBase();
template hkRefPtr<BSRagdollContactListenerModifier>::hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> const *);
template BSTScrapSet<bhkPhysicsSystem *>::Entry::Entry(BSTScrapSet<bhkPhysicsSystem *>::Entry const &);
template BSTScrapSet<bhkPhysicsSystem *>::Entry::Entry();
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::~BSTArrayAllocatorFunctor();
template BSTBTree<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>();
template BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>();
template BSTScatterTable<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>::~BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>();
template BSTScrapSet<bhkPhysicsSystem *>::~BSTScrapSet();
template BSTSetBase<BSTSetTraits<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>::~BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>();
template BSTSingletonSDM<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>();
template BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<bhkPhysicsSystem>::~NiPointer();
template hkRefPtr<BSRagdollContactListenerModifier>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template BSTScrapSet<bhkPhysicsSystem *>::Entry::~Entry();
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template NiPointer<bhkPhysicsSystem> & NiPointer<bhkPhysicsSystem>::operator=(NiPointer<bhkPhysicsSystem> const &);
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(bhkPhysicsSystem *const &);
template void hkRefPtr<BSRagdollContactListenerModifier>::operator=(BSRagdollContactListenerModifier *);
template BSTScrapSet<bhkPhysicsSystem *>::Entry const & BSTScrapSet<bhkPhysicsSystem *>::Entry::operator=(BSTScrapSet<bhkPhysicsSystem *>::Entry const &);
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(bhkPhysicsSystem *const &);
template bool NiPointer<bhkPhysicsSystem>::operator==(NiPointer<bhkPhysicsSystem> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template int const & hkArrayBase<int>::operator[](int) const;
template hknpBodyId const & hkArrayBase<hknpBodyId>::operator[](int) const;
template bhkPhysicsSystem * NiPointer<bhkPhysicsSystem>::Acquire(bhkPhysicsSystem *);
template bool BSTScrapSet<bhkPhysicsSystem *>::AddElementUnique(bhkPhysicsSystem *const &);
template bool BSTSetBase<BSTSetTraits<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::AddElementUnique(NiPointer<bhkPhysicsSystem> const &);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1760>::Allocate(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> *) const;
template void BSTSmallArrayHeapAllocator<1760>::Deallocate();
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::Destroy(BSRagdollContactListenerModifierInterface *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> *);
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template bool BSTSetBase<BSTSetTraits<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::GetIsElement(NiPointer<bhkPhysicsSystem> const &) const;
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>::Hash(NiPointer<bhkPhysicsSystem> const &) const;
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> *);
template void BSTSingletonSDM<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>::KillSDM();
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &);
template unsigned int BSTSmallArrayHeapAllocator<1760>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<1760>::QBuffer();
template NiPointer<bhkPhysicsSystem> const & BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>::QKey() const;
template NiPointer<bhkPhysicsSystem> const & BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>::QKey() const;
template bhkPhysicsSystem *const & BSTScrapSet<bhkPhysicsSystem *>::Entry::QKey() const;
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template NiPointer<bhkPhysicsSystem> const & BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>::QValue() const;
template NiPointer<bhkPhysicsSystem> const & BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>::QValue() const;
template bhkPhysicsSystem *const & BSTScrapSet<bhkPhysicsSystem *>::Entry::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void NiPointer<bhkPhysicsSystem>::Release(bhkPhysicsSystem *);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl(NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScrapSet<bhkPhysicsSystem *>::Entry::SetValue(bhkPhysicsSystem *const &);
template hkResult hkArrayBase<unsigned int>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned int>::_setSize(hkMemoryAllocator &, int);
template short const * hkArrayBase<short>::begin() const;
template unsigned int * hkArrayBase<unsigned int>::begin();
template short const * hkArrayBase<short>::end() const;
template int hkFlags<void, int>::get(int) const;
template int hkArrayBase<hkaBone>::getSize() const;
template hkResult hkArray<unsigned int, hkContainerHeapAllocator>::reserve(int);
template void hkArray<unsigned int, hkContainerHeapAllocator>::setSize(int);
template BSRagdollContactListenerModifier * hkRefPtr<BSRagdollContactListenerModifier>::val() const;

#ifdef BETAVERSION
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1920>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<1920> *);
template BSTSmallArrayHeapAllocator<1920>::BSTSmallArrayHeapAllocator();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1920>>::~BSTArrayAllocatorFunctor();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1920>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1920>::Allocate(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1920>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<1920>::Deallocate();
template unsigned int BSTSmallArrayHeapAllocator<1920>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<1920>::QBuffer();
#endif
