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
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/fileio/tesdatahandler.h"

template unsigned int BSCRC32::CRC<BSResource::ID>(BSResource::ID const &, unsigned int);
template unsigned int BSCRC32::CRC<BSResource::ID, BSIntToType<12>>(BSResource::ID const &, unsigned int, BSIntToType<12>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::GetAt<BSResource::ID>(BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> const *, unsigned int, BSResource::ID const &, BSResource::ID &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::KillTable<void (BSResource::ID const &, BSResource::ID const &)>(void (&)(BSResource::ID const &, BSResource::ID const &), bool);
template BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>();
template BSTScatterTable<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BSResource::ID>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>();
template BSTSet<BSResource::ID, BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<BSResource::ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::BSTSetKeyValuePolicy(BSResource::ID const &, BSResource::ID const &);
template BSTSmallArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, 4>::BSTSmallArray();
template BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::~BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>();
template BSTEventSink<BSResource::ArchiveRegisteredEvent>::~BSTEventSink();
template BSTEventSink<TESDataHandlerPostBuildFileListEvent>::~BSTEventSink();
template BSTScatterTable<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableDefaultHashPolicy<BSResource::ID>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>();
template BSTSetBase<BSTSetTraits<BSResource::ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::~BSTSetKeyValuePolicy();
template BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<BSFixedString, BSResource::LooseFileLocation *>::~BSTTuple();
template bool BSTSetBase<BSTSetTraits<BSResource::ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::AddElement(BSResource::ID const &);
template BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> *);
template void BSTArray<BSTTuple<BSFixedString, BSResource::LooseFileLocation *>, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template bool BSTSetBase<BSTSetTraits<BSResource::ID, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::GetIsElement(BSResource::ID const &) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> *);
template unsigned int BSTScatterTableDefaultHashPolicy<BSResource::ID>::Hash(BSResource::ID const &) const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(BSResource::ID const &, BSResource::ID const &);
template BSResource::ID const & BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::QKey() const;
template BSResource::ID const & BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSResource::ID const & BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>::QKey() const;
template BSResource::ID const & BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::QKey() const;
template BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage>::QValue() const;
template BSResource::ID const & BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>::QValue() const;
template BSResource::ID const & BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::QValue() const;
template void BSTEventSource<TESDataHandlerPostBuildFileListEvent>::RegisterSink(BSTEventSink<TESDataHandlerPostBuildFileListEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSResource::AsyncStream>::Release(BSResource::AsyncStream *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(BSResource::ID const &, BSResource::ID const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSResource::ID>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSResource::ID, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BSResource::ID, unsigned int, BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BSResource::ID, BSResource::ID, BSTSetKeyValuePolicy>::SetValue(BSResource::ID const &);
template void BSTSetKeyValuePolicy<BSResource::ID, BSResource::ID>::SetValue(BSResource::ID const &);
template void BSTEventSource<TESDataHandlerPostBuildFileListEvent>::UnregisterSink(BSTEventSink<TESDataHandlerPostBuildFileListEvent> *);
