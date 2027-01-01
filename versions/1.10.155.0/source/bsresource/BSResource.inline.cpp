// The inline functions and templates of headers that the original's compiler wrote out for BSResource.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { struct __declspec(dllexport) NameFoundEvent; }
namespace BSResource { class __declspec(dllexport) LocationTraverser; }
namespace BSResource { class __declspec(dllexport) Location; }

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresource.local.h"
#include "bsresource/bsresourcearchive2.local.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSResource::DevNull::NullStream *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSResource::NameFoundEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSResource::NameFoundEvent> *const &);
template bool BSResource::SDirectory2::Exists<BSResource::SDirectory2::WriterHandlePolicy>(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy> const &, BSResource::ID const &);
template unsigned int Find<BSTEventSink<BSResource::NameFoundEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::NameFoundEvent> *, BSTEventSink<BSResource::NameFoundEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::NameFoundEvent> *>(BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::NameFoundEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSResource::NameFoundEvent> *, BSTEventSink<BSResource::NameFoundEvent> *> const &);
template unsigned int Find<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::NameFoundEvent> *>(BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::NameFoundEvent> *const &);
template unsigned int FindFirstGreaterEqualSorted<BSFixedString, ArrayQuickSortFunctor<BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &, ArrayQuickSortFunctor<BSFixedString> const &);
template unsigned int FindFirstGreaterEqualSorted<BSFixedString, ArrayQuickSortFunctor<BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &, ArrayQuickSortFunctor<BSFixedString> const &, bool &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::GetAt<BSResource::IEntryDB *>(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSResource::IEntryDB *&) const;
template bool IsInArray<BSTEventSink<BSResource::NameFoundEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::NameFoundEvent> *, BSTEventSink<BSResource::NameFoundEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::NameFoundEvent> *>(BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::NameFoundEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSResource::NameFoundEvent> *, BSTEventSink<BSResource::NameFoundEvent> *> const &);
template bool IsInArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::NameFoundEvent> *>(BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::NameFoundEvent> *const &);
template bool IsInSortedArray<BSFixedString, ArrayQuickSortFunctor<BSFixedString>, BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &, ArrayQuickSortFunctor<BSFixedString> const &);
template bool IsInSortedArray<BSFixedString, BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::KillTable<void (unsigned int const &, BSResource::IEntryDB *const &)>(void (&)(unsigned int const &, BSResource::IEntryDB *const &), bool);
template bool BSResource::SDirectory2::Retrieve<BSResource::SDirectory2::ReaderHandlePolicy>(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> const &, BSResource::ID const &, BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSResource::IEntryDB *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::NoOpPreviousValueFunctor>(unsigned int const &, BSResource::IEntryDB *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::NoOpPreviousValueFunctor &);
template unsigned int SortedFind<BSFixedString, ArrayQuickSortFunctor<BSFixedString>, BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &, ArrayQuickSortFunctor<BSFixedString> const &);
template unsigned int SortedFind<BSFixedString, BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &, BSFixedString const &);
template unsigned int SortedInsert<BSFixedString, ArrayQuickSortFunctor<BSFixedString>, BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> &, BSFixedString const &, ArrayQuickSortFunctor<BSFixedString> const &);
template unsigned int SortedInsert<BSFixedString, BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> &, BSFixedString const &);
template BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy> && std::move<BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy> &>(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy> &);
template BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSResource::NameFoundEvent> *>::BSTArrayConstIterator(BSTEventSink<BSResource::NameFoundEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSResource::NameFoundEvent> *>::BSTArrayIterator(BSTEventSink<BSResource::NameFoundEvent> **);
template BSTEventSource<BSResource::NameFoundEvent>::BSTEventSource();
template BSTHashMap<unsigned int, BSResource::IEntryDB *, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::ScatterTableType>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSResource::IEntryDB *, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::ScatterTableType<unsigned int, BSResource::IEntryDB *>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator, 128>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, BSResource::IEntryDB *>::BSTScatterTableDefaultKVStorage(unsigned int const &, BSResource::IEntryDB *const &);
template BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSResource::IEntryDB *const &);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::BSTScatterTableKernel();
template BSTSingletonSDM<BSResource::DevNull, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSResource::EventSources, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSResource::ExtensionToDB, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSResource::GlobalLocations, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<BSResource::GlobalPaths, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::DevNull, BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::EventSources, BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::ExtensionToDB, BSTSingletonSDMOpStaticBuffer<BSResource::ExtensionToDB>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalLocations, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalPaths, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::ExtensionToDB>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy>::BSTSmartPointer(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy> &&);
template BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::WriterHandlePolicy>::BSTSmartPointer();
template BSResource::Hash::HPol<unsigned int>::HPol();
template BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::ScatterTableType<unsigned int, BSResource::IEntryDB *>::ScatterTableType();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(BSResource::IEntryDB **);
template BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSResource::NameFoundEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSResource::NameFoundEvent> *>::~BSTArrayIterator();
template BSTHashMap<unsigned int, BSResource::IEntryDB *, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::ScatterTableType>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSResource::IEntryDB *, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::ScatterTableType<unsigned int, BSResource::IEntryDB *>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator, 128>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::~BSTScatterTableKernel();
template BSTSingletonSDM<BSResource::DevNull, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSResource::EventSources, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSResource::ExtensionToDB, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSResource::GlobalLocations, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<BSResource::GlobalPaths, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::DevNull, BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::EventSources, BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::ExtensionToDB, BSTSingletonSDMOpStaticBuffer<BSResource::ExtensionToDB>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalLocations, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalPaths, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::ExtensionToDB>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>::~BSTSingletonSDMOpStaticBuffer();
template BSResource::Hash::HPol<unsigned int>::~HPol();
template BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::ScatterTableType<unsigned int, BSResource::IEntryDB *>::~ScatterTableType();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::NoOpPreviousValueFunctor::operator=(BSResource::IEntryDB *const &);
template bool BSTArrayConstIterator<BSTEventSink<BSResource::NameFoundEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSResource::NameFoundEvent> *> const &) const;
template BSTEventSink<BSResource::NameFoundEvent> *const & BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSResource::NameFoundEvent> *& BSTArrayIterator<BSTEventSink<BSResource::NameFoundEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSResource::NameFoundEvent> *> & BSTArrayIterator<BSTEventSink<BSResource::NameFoundEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSResource::NameFoundEvent> *, BSTEventSink<BSResource::NameFoundEvent> *>::operator()(BSTEventSink<BSResource::NameFoundEvent> *const &, BSTEventSink<BSResource::NameFoundEvent> *const &) const;
template int ArrayQuickSortFunctor<BSFixedString>::operator()(BSFixedString const &, BSFixedString const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::AlwaysMatchExtractValueFunctor::operator()(unsigned int const &, BSResource::IEntryDB *const &) const;
template unsigned int BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSResource::NameFoundEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>, 128>::Allocate(unsigned int) const;
template void BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::ConstructEntry(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, BSResource::IEntryDB *const &);
template BSResource::DevNull * BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>::Create();
template BSResource::EventSources * BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>::Create();
template BSResource::GlobalPaths * BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>::Create();
template void StaticAllocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>, 128>::Deallocate(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>::Destroy(BSResource::DevNull *);
template void BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>::Destroy(BSResource::EventSources *);
template void BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>::Destroy(BSResource::GlobalLocations *);
template void BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>::Destroy(BSResource::GlobalPaths *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSResource::IEntryDB *, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::ScatterTableType<unsigned int, BSResource::IEntryDB *>>>::GetAt(unsigned int const &, BSResource::IEntryDB *&) const;
template BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::GetAt(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::GetAtImpl(unsigned int const &, BSResource::IEntryDB *&) const;
template BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSResource::Hash::HPol<unsigned int>::Hash(unsigned int const &);
template BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<BSResource::DevNull, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSResource::EventSources, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSResource::GlobalPaths, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::DevNull, BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::EventSources, BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalPaths, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>>>::InitSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::InitializeTable(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::Insert(unsigned int, BSFixedString const &);
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTSingletonSDM<BSResource::DevNull, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSResource::EventSources, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSResource::GlobalLocations, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSResource::GlobalPaths, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::DevNull, BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::EventSources, BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalLocations, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalPaths, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>>>::KillSDM();
template void BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::NoOpFunctor(unsigned int const &, BSResource::IEntryDB *const &);
template void BSTEventSource<BSResource::NameFoundEvent>::Notify(BSResource::NameFoundEvent const &);
template void * BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSResource::ExtensionToDB>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>::QBuffer();
template BSResource::DevNull & BSTSingletonSDM<BSResource::DevNull, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::EventSources & BSTSingletonSDM<BSResource::EventSources, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::ExtensionToDB & BSTSingletonSDM<BSResource::ExtensionToDB, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::GlobalLocations & BSTSingletonSDM<BSResource::GlobalLocations, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::GlobalPaths & BSTSingletonSDM<BSResource::GlobalPaths, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSResource::DevNull & BSTSingletonSDMBase<BSTSDMTraits<BSResource::DevNull, BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>>>::QInstance();
template BSResource::EventSources & BSTSingletonSDMBase<BSTSDMTraits<BSResource::EventSources, BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>>>::QInstance();
template BSResource::ExtensionToDB & BSTSingletonSDMBase<BSTSDMTraits<BSResource::ExtensionToDB, BSTSingletonSDMOpStaticBuffer<BSResource::ExtensionToDB>>>::QInstance();
template BSResource::GlobalLocations & BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalLocations, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>>>::QInstance();
template BSResource::GlobalPaths & BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalPaths, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>>>::QInstance();
template BSResource::DevNull *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::DevNull, BSTSingletonSDMOpStaticBuffer<BSResource::DevNull>>>::QInstancePtr();
template BSResource::EventSources *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::EventSources, BSTSingletonSDMOpStaticBuffer<BSResource::EventSources>>>::QInstancePtr();
template BSResource::ExtensionToDB *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::ExtensionToDB, BSTSingletonSDMOpStaticBuffer<BSResource::ExtensionToDB>>>::QInstancePtr();
template BSResource::GlobalLocations *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalLocations, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>>>::QInstancePtr();
template BSResource::GlobalPaths *& BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalPaths, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalPaths>>>::QInstancePtr();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSResource::IEntryDB *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::QTerminatorAddr();
template BSResource::IEntryDB *const & BSTScatterTableDefaultKVStorage<unsigned int, BSResource::IEntryDB *>::QValue() const;
template BSResource::IEntryDB *const & BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<BSResource::NameFoundEvent>::RegisterSink(BSTEventSink<BSResource::NameFoundEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::Rehash();
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSResource::IEntryDB *, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::ScatterTableType<unsigned int, BSResource::IEntryDB *>>>::RemoveAt(unsigned int const &, BSResource::IEntryDB *&);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::RemoveAt(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSResource::IEntryDB *&);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::RemoveAtImpl(unsigned int const &, BSResource::IEntryDB *&);
template void BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSResource::IEntryDB *, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::ScatterTableType<unsigned int, BSResource::IEntryDB *>>>::SetAt(unsigned int const &, BSResource::IEntryDB *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::SetAt(BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::SetAtImpl(unsigned int const &, BSResource::IEntryDB *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage, BSResource::Hash::HPol<unsigned int>, BSTStaticHashMapBase<unsigned int, BSResource::IEntryDB *, 128, BSResource::Hash::HPol>::Allocator<BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>>, 128>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSResource::IEntryDB *>::SetValue(BSResource::IEntryDB *const &);
template void BSTScatterTableEntry<unsigned int, BSResource::IEntryDB *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSResource::IEntryDB *const &);
template void BSTEventSource<BSResource::NameFoundEvent>::UnregisterSink(BSTEventSink<BSResource::NameFoundEvent> *);
template BSTArrayIterator<BSTEventSink<BSResource::NameFoundEvent> *> BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSResource::NameFoundEvent> *> BSTArray<BSTEventSink<BSResource::NameFoundEvent> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSResource::ExtensionToDB * BSTSingletonSDMOpStaticBuffer<BSResource::ExtensionToDB>::Create();
template BSResource::GlobalLocations * BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>::Create();
template void BSTSingletonSDM<BSResource::ExtensionToDB, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSResource::GlobalLocations, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::ExtensionToDB, BSTSingletonSDMOpStaticBuffer<BSResource::ExtensionToDB>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSResource::GlobalLocations, BSTSingletonSDMOpStaticBuffer<BSResource::GlobalLocations>>>::InitSDM();
#endif
