// The inline functions and templates of headers that the original's compiler wrote out for BSRagdollContactListenerModifierInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBitField;
struct __declspec(dllexport) hkResult;
struct __declspec(dllexport) hknpEvent;
class __declspec(dllexport) hknpRagdoll;
class __declspec(dllexport) hkSimdFloat32;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkphysicssystem.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/animation/bsragdollcontactlistenermodifierinterface.h"
#include "game/ai/animation/bsragdollcontactlistenermodifierinterface.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsragdollcontactlistenermodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSCRC32::CRC<NiPointer<bhkPhysicsSystem>>(NiPointer<bhkPhysicsSystem> const &, unsigned int);
template unsigned int BSCRC32::CRC<NiPointer<bhkPhysicsSystem>>(NiPointer<bhkPhysicsSystem> const &, unsigned int, BSIntToType<8>);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<NiPointer<bhkPhysicsSystem>>(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> const *, unsigned int, NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> &) const;
template bool BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, bhkPhysicsSystem *const &, bhkPhysicsSystem *const &, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &)>(void (&)(NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &), bool);
template int BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresent<BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *, unsigned int, NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl<BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int * hkMemoryAllocator::_bufAlloc<unsigned int>(int &);
template void hkArrayUtil::construct<unsigned int>(unsigned int *, int, hkTrait::TraitBool<1>);
template BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<1760> *);
template BSTArrayConstIterator<ContactListenerData>::BSTArrayConstIterator(ContactListenerData const *);
template BSTArrayConstIterator<ContactListenerData>::BSTArrayConstIterator(BSTArrayConstIterator<ContactListenerData> const &);
template BSTArrayIterator<ContactListenerData>::BSTArrayIterator(ContactListenerData *);
template BSTArrayIterator<ContactListenerData>::BSTArrayIterator(BSTArrayIterator<ContactListenerData> const &);
template BSTBTree<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTScatterTable<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *, NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTScrapSet<bhkPhysicsSystem *>::BSTScrapSet(unsigned int);
template BSTSet<NiPointer<bhkPhysicsSystem>, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<NiPointer<bhkPhysicsSystem>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>::BSTSetKeyValuePolicy(NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &);
template BSTSingletonSDM<BSRagdollContactListenerModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<ContactListenerData, 20>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<1760>::BSTSmallArrayHeapAllocator();
template NiPointer<bhkPhysicsSystem>::NiPointer(NiPointer<bhkPhysicsSystem> const &);
template NiPointer<bhkPhysicsSystem>::NiPointer(bhkPhysicsSystem *);
template NiPointer<bhkPhysicsSystem>::NiPointer();
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template hkArray<unsigned int, hkContainerHeapAllocator>::hkArray(int);
template hkArrayBase<unsigned int>::hkArrayBase();
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::hkBitFieldBase();
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::hkBitFieldStorage();
template hkRefPtr<BSRagdollContactListenerModifier>::hkRefPtr();
template hkRefPtr<hknpRagdoll>::hkRefPtr();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTScrapSet<bhkPhysicsSystem *>::Entry::Entry(BSTScrapSet<bhkPhysicsSystem *>::Entry const &);
template BSTScrapSet<bhkPhysicsSystem *>::Entry::Entry();
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<ContactListenerData>::~BSTArrayConstIterator();
template BSTArrayIterator<ContactListenerData>::~BSTArrayIterator();
template BSTBTree<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTScatterTable<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTScrapSet<bhkPhysicsSystem *>::~BSTScrapSet();
template BSTSet<NiPointer<bhkPhysicsSystem>, ::BSTScatterTableDefaultHashPolicy>::~BSTSet();
template BSTSetBase<BSTSetTraits<NiPointer<bhkPhysicsSystem>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>::~BSTSetKeyValuePolicy();
template BSTSingletonSDM<BSRagdollContactListenerModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<bhkPhysicsSystem>::~NiPointer();
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::~hkBitFieldBase();
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::~hkBitFieldStorage();
template hkRefPtr<BSRagdollContactListenerModifier>::~hkRefPtr();
template hkRefPtr<hknpRagdoll>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template BSTScrapSet<bhkPhysicsSystem *>::Entry::~Entry();
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTArrayIterator<ContactListenerData> const & BSTArrayIterator<ContactListenerData>::operator=(BSTArrayIterator<ContactListenerData> const &);
template NiPointer<bhkPhysicsSystem> & NiPointer<bhkPhysicsSystem>::operator=(NiPointer<bhkPhysicsSystem> const &);
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(bhkPhysicsSystem *const &);
template void hkRefPtr<BSRagdollContactListenerModifier>::operator=(BSRagdollContactListenerModifier *);
template void hkRefPtr<hknpRagdoll>::operator=(hknpRagdoll *);
template BSTScrapSet<bhkPhysicsSystem *>::Entry const & BSTScrapSet<bhkPhysicsSystem *>::Entry::operator=(BSTScrapSet<bhkPhysicsSystem *>::Entry const &);
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(bhkPhysicsSystem *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(NiPointer<bhkPhysicsSystem> const &);
template bool NiPointer<bhkPhysicsSystem>::operator==(NiPointer<bhkPhysicsSystem> const &) const;
template bool BSTArrayConstIterator<ContactListenerData>::operator!=(BSTArrayConstIterator<ContactListenerData> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template ContactListenerData & BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::operator[](unsigned int);
template int const & hkArrayBase<int>::operator[](int) const;
template hknpBodyId const & hkArrayBase<hknpBodyId>::operator[](int) const;
template struct EmitConversion<hkRefPtr<BSRagdollContactListenerModifier>, BSRagdollContactListenerModifier *>;
template struct EmitConversion<hkRefPtr<hknpWorld>, hknpWorld *>;
template hkaSkeleton const * hkRefPtr<hkaSkeleton const>::operator->() const;
template BSRagdollContactListenerModifier * hkRefPtr<BSRagdollContactListenerModifier>::operator->() const;
template hkbBoneIndexArray * hkRefPtr<hkbBoneIndexArray>::operator->() const;
template hknpRagdoll * hkRefPtr<hknpRagdoll>::operator->() const;
template ContactListenerData & BSTArrayIterator<ContactListenerData>::operator*() const;
template BSTArrayIterator<ContactListenerData> & BSTArrayIterator<ContactListenerData>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template BSContainer::ForEachResult BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template bhkPhysicsSystem * NiPointer<bhkPhysicsSystem>::Acquire(bhkPhysicsSystem *);
template bool BSTScrapSet<bhkPhysicsSystem *>::AddElementUnique(bhkPhysicsSystem *const &);
template bool BSTSetBase<BSTSetTraits<NiPointer<bhkPhysicsSystem>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElementUnique(NiPointer<bhkPhysicsSystem> const &);
template unsigned int BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::AddUninitialized();
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1760>::Allocate(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::Clear(bool);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *, NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *) const;
template void BSTSmallArrayHeapAllocator<1760>::Deallocate();
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::Destroy(BSRagdollContactListenerModifierInterface *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *);
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> const *, unsigned int, NiPointer<bhkPhysicsSystem> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> &) const;
template unsigned int BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::GetIndex(BSTArrayIterator<ContactListenerData>);
template bool BSTSetBase<BSTSetTraits<NiPointer<bhkPhysicsSystem>, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(NiPointer<bhkPhysicsSystem> const &) const;
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>::Hash(NiPointer<bhkPhysicsSystem> const &) const;
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *);
template void BSTSingletonSDM<BSRagdollContactListenerModifierInterface, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>::KillSDM();
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &);
template unsigned int BSTSmallArrayHeapAllocator<1760>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<1760>::QBuffer();
template NiPointer<bhkPhysicsSystem> const & BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>::QKey() const;
template NiPointer<bhkPhysicsSystem> const & BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>::QKey() const;
template bhkPhysicsSystem *const & BSTScrapSet<bhkPhysicsSystem *>::Entry::QKey() const;
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template NiPointer<bhkPhysicsSystem> const & BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>::QValue() const;
template NiPointer<bhkPhysicsSystem> const & BSTSetKeyValuePolicy<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>>::QValue() const;
template bhkPhysicsSystem *const & BSTScrapSet<bhkPhysicsSystem *>::Entry::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1760>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1760>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void NiPointer<bhkPhysicsSystem>::Release(bhkPhysicsSystem *);
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::RemoveAt(BSTArrayIterator<ContactListenerData>);
template BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::RemoveFast(BSTArrayIterator<ContactListenerData>);
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::RemoveFast(unsigned int, unsigned int);
template void BSTScrapSet<bhkPhysicsSystem *>::Entry::Set(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *);
template bool BSTHashMapBase<BSTHashMapTraits<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template bool BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::SetAtIfNotPresentImpl(NiPointer<bhkPhysicsSystem> const &, NiPointer<bhkPhysicsSystem> const &);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScrapSet<bhkPhysicsSystem *>::Entry::SetValue(bhkPhysicsSystem *const &);
template void BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *, BSTScrapSet<bhkPhysicsSystem *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template hkResult hkArrayBase<unsigned int>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned int>::_setDataUnchecked(unsigned int *, int, int);
template void hkArrayBase<unsigned int>::_setSize(hkMemoryAllocator &, int);
template BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::begin();
template short const * hkArrayBase<short>::begin() const;
template unsigned int * hkArrayBase<unsigned int>::begin();
template BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>::end();
template short const * hkArrayBase<short>::end() const;
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::fillUnusedBits(int);
template int hkFlags<void, int>::get(int) const;
template struct Emit<const hkArray<hknpBodyId, hkContainerHeapAllocator> & (hknpPhysicsSystem::*)() const, &hknpPhysicsSystem::getBodyIds>;
template int hkArrayBase<hkaBone>::getSize() const;
template hkResult hkArray<unsigned int, hkContainerHeapAllocator>::reserve(int);
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::resize(int, int);
template void hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::resize(int, int);
template void hkArray<unsigned int, hkContainerHeapAllocator>::setSize(int);
template hknpPhysicsSystemData const * hkRefPtr<hknpPhysicsSystemData const>::val() const;
template BSRagdollContactListenerModifier * hkRefPtr<BSRagdollContactListenerModifier>::val() const;
template hknpWorld * hkRefPtr<hknpWorld>::val() const;

#ifdef BETAVERSION
template BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1920>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<1920> *);
template BSTSmallArrayHeapAllocator<1920>::BSTSmallArrayHeapAllocator();
template BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiPointer<bhkPhysicsSystem>, NiPointer<bhkPhysicsSystem>, ::BSTSetKeyValuePolicy> const *, unsigned int);
template BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1920>>::~BSTArrayAllocatorFunctor();
template ContactListenerData & BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::operator[](unsigned int);
template unsigned int BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1920>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1920>::Allocate(unsigned int, unsigned int);
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1920>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<1920>::Deallocate();
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::GetIndex(BSTArrayIterator<ContactListenerData>);
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<1920>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<1920>::QBuffer();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1920>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<1920>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::RemoveAt(BSTArrayIterator<ContactListenerData>);
template BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::RemoveFast(BSTArrayIterator<ContactListenerData>);
template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::begin();
template BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1920>>::end();
#endif
