// The inline functions and templates of headers that the original's compiler wrote out for AppResourceCaching.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) Stream; }

#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/misc/appresourcecaching.local.h"
#include "shared/fileio/tesdatahandler.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(AppResourceCaching::CacheESMOp *);
template unsigned int BSCRC32::CRC<BSResource::ID>(BSResource::ID const &, unsigned int);
template unsigned int BSCRC32::CRC<BSResource::ID, BSIntToType<12>>(BSResource::ID const &, unsigned int, BSIntToType<12>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSResource::ID const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<BSResource::ID>(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const *, unsigned int, BSResource::ID const &, BSResource::ID &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, unsigned int const &)>(void (&)(unsigned int const &, unsigned int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (BSResource::ID const &, BSResource::ID const &)>(void (&)(BSResource::ID const &, BSResource::ID const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSResource::ID const &, unsigned int const &)>(void (&)(BSResource::ID const &, unsigned int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, unsigned int, BSResource::ID const &, BSResource::ID const &, BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSResource::ID const &, BSResource::ID const &, BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::BSTArray();
template BSTScatterTable<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSResource::ID>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::BSTScatterTableDefaultKVStorage(BSResource::ID const &, unsigned int const &);
template BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSResource::ID const &, unsigned int const &);
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, BSResource::ID const &, BSResource::ID const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<BSResource::ID, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<BSResource::ID, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::BSTSetKeyValuePolicy(BSResource::ID const &, BSResource::ID const &);
template BSTSingletonSDM<AppResourceCaching::Manager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::Manager, BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, 4>::BSTSmallArray();
template BSTSmartPointer<BSResource::ICacheDriveOp, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSResource::CacheDrive::Op *);
template BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::~BSTArray();
template BSTEventSink<BSResource::ArchiveRegisteredEvent>::~BSTEventSink();
template BSTEventSink<TESDataHandlerPostBuildFileListEvent>::~BSTEventSink();
template BSTHashMap<unsigned int, unsigned int, AppResourceCaching::NameSet::MPol>::~BSTHashMap();
template BSTHashMap<BSResource::ID, unsigned int, AppResourceCaching::NameSet::MPol>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, AppResourceCaching::NameSet::MPol<unsigned int, unsigned int>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSResource::ID, unsigned int, AppResourceCaching::NameSet::MPol<BSResource::ID, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSResource::ID>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<BSResource::ID, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::~BSTSetKeyValuePolicy();
template BSTSingletonSDM<AppResourceCaching::Manager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::Manager, BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSResource::ICacheDriveOp, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<BSFixedString, BSResource::LooseFileLocation *>::~BSTTuple();
template AppResourceCaching::NameSet::MPol<unsigned int, unsigned int>::~MPol();
template AppResourceCaching::NameSet::MPol<BSResource::ID, unsigned int>::~MPol();
template BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSResource::CacheDrive::Task *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(BSResource::ID const &);
template bool BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BSResource::CacheDrive::Task * BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSResource::CacheDrive::Op * BSTSmartPointerIntrusiveRefCount<BSResource::CacheDrive::Op>::Acquire(BSResource::CacheDrive::Op *);
template BSResource::CacheDrive::Task * BSTSmartPointerIntrusiveRefCount<BSResource::CacheDrive::Task>::Acquire(BSResource::CacheDrive::Task *);
template bool BSTSetBase<BSTSetTraits<BSResource::ID, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(BSResource::ID const &);
template BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, AppResourceCaching::NameSet::MPol<unsigned int, unsigned int>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSResource::ID, unsigned int, AppResourceCaching::NameSet::MPol<BSResource::ID, unsigned int>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSResource::ID const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, BSResource::ID const &, BSResource::ID const &);
template AppResourceCaching::Manager * BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *) const;
template void BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>::Destroy(AppResourceCaching::Manager *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *);
template void BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSResource::ID const &) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const *, unsigned int, BSResource::ID const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(BSResource::ID const &, BSResource::ID &) const;
template bool BSTSetBase<BSTSetTraits<BSResource::ID, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(BSResource::ID const &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *);
template struct Emit<BSResource::ICacheDriveOp * (*)(const BSTSmartPointer<BSResource::ICacheDriveOp, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template unsigned int BSTScatterTableDefaultHashPolicy<BSResource::ID>::Hash(BSResource::ID const &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<AppResourceCaching::Manager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::Manager, BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>>>::InitSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *);
template void BSTSingletonSDM<AppResourceCaching::Manager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::Manager, BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>>>::KillSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSResource::ID const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(BSResource::ID const &, BSResource::ID const &);
template void * BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>::QBuffer();
template AppResourceCaching::Manager & BSTSingletonSDM<AppResourceCaching::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template AppResourceCaching::Manager & BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::Manager, BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>>>::QInstance();
template AppResourceCaching::Manager *& BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::Manager, BSTSingletonSDMOpStaticBuffer<AppResourceCaching::Manager>>>::QInstancePtr();
template BSResource::ID const & BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::QKey() const;
template BSResource::ID const & BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSResource::ID const & BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>::QKey() const;
template BSResource::ID const & BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::QKey() const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSResource::ID const & BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>::QValue() const;
template BSResource::ID const & BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::QValue() const;
template void BSTEventSource<TESDataHandlerPostBuildFileListEvent>::RegisterSink(BSTEventSink<TESDataHandlerPostBuildFileListEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSResource::AsyncStream>::Release(BSResource::AsyncStream *);
template void BSTSmartPointerIntrusiveRefCount<BSResource::ICacheDriveOp>::Release(BSResource::ICacheDriveOp *);
template void BSTSmartPointerIntrusiveRefCount<BSResource::CacheDrive::Op>::Release(BSResource::CacheDrive::Op *);
template void BSTSmartPointerIntrusiveRefCount<BSResource::CacheDrive::Task>::Release(BSResource::CacheDrive::Task *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, AppResourceCaching::NameSet::MPol<unsigned int, unsigned int>>>::SetAt(unsigned int const &, unsigned int const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSResource::ID, unsigned int, AppResourceCaching::NameSet::MPol<BSResource::ID, unsigned int>>>::SetAt(BSResource::ID const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(BSResource::ID const &, BSResource::ID const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage, AppResourceCaching::Internal::HPol<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>::SetValue(BSResource::ID const &);
template void BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::SetValue(BSResource::ID const &);
template void BSTEventSource<TESDataHandlerPostBuildFileListEvent>::UnregisterSink(BSTEventSink<TESDataHandlerPostBuildFileListEvent> *);

#ifdef BETAVERSION
template BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::~BSTScatterTableDefaultKVStorage();
#endif
