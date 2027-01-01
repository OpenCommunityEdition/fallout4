// The inline functions and templates of headers that the original's compiler wrote out for AppResourceCaching.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) Stream; }

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/fileio/tesdatahandler.h"

template unsigned int BSCRC32::CRC<BSResource::ID>(BSResource::ID const &, unsigned int);
template unsigned int BSCRC32::CRC<BSResource::ID, BSIntToType<12>>(BSResource::ID const &, unsigned int, BSIntToType<12>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<BSResource::ID>(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const *, unsigned int, BSResource::ID const &, BSResource::ID &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (BSResource::ID const &, BSResource::ID const &)>(void (&)(BSResource::ID const &, BSResource::ID const &), bool);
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
template BSTSmallArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, 4>::BSTSmallArray();
template BSTSmartPointer<BSResource::ICacheDriveOp, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSResource::CacheDrive::Op *);
template BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::~BSTArray();
template BSTEventSink<BSResource::ArchiveRegisteredEvent>::~BSTEventSink();
template BSTEventSink<TESDataHandlerPostBuildFileListEvent>::~BSTEventSink();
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
template BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSResource::ICacheDriveOp, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSResource::CacheDrive::Op, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<BSFixedString, BSResource::LooseFileLocation *>::~BSTTuple();
template BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::CacheDrive::Task, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSResource::CacheDrive::Task *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(BSResource::ID const &);
template BSResource::CacheDrive::Op * BSTSmartPointerIntrusiveRefCount<BSResource::CacheDrive::Op>::Acquire(BSResource::CacheDrive::Op *);
template BSResource::CacheDrive::Task * BSTSmartPointerIntrusiveRefCount<BSResource::CacheDrive::Task>::Acquire(BSResource::CacheDrive::Task *);
template bool BSTSetBase<BSTSetTraits<BSResource::ID, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(BSResource::ID const &);
template BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, BSResource::ID const &, BSResource::ID const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *);
template void BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const *, unsigned int, BSResource::ID const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(BSResource::ID const &, BSResource::ID &) const;
template bool BSTSetBase<BSTSetTraits<BSResource::ID, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(BSResource::ID const &) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *);
template unsigned int BSTScatterTableDefaultHashPolicy<BSResource::ID>::Hash(BSResource::ID const &) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(BSResource::ID const &, BSResource::ID const &);
template BSResource::ID const & BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::QKey() const;
template BSResource::ID const & BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSResource::ID const & BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>::QKey() const;
template BSResource::ID const & BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::QKey() const;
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
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(BSResource::ID const &, BSResource::ID const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BSResource::ID, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BSResource::ID, BSResource::ID, ::BSTSetKeyValuePolicy>::SetValue(BSResource::ID const &);
template void BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::SetValue(BSResource::ID const &);
template void BSTEventSource<TESDataHandlerPostBuildFileListEvent>::UnregisterSink(BSTEventSink<TESDataHandlerPostBuildFileListEvent> *);
