// The inline functions and templates of headers that the original's compiler wrote out for BSXAudio2DataSrc.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSAudioDataSrcBase;
struct __declspec(dllexport) BSXAudio2StreamEvent;
namespace RiffFile { struct __declspec(dllexport) RiffMetaData; }
namespace BSResource { class __declspec(dllexport) Stream; }
namespace BSResource { class __declspec(dllexport) AsyncStream; }
class __declspec(dllexport) BSXAudio2DataSrc;
class __declspec(dllexport) BSAudioManager;
class __declspec(dllexport) BSXAudio2StreamState;

#include <new>
#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/xaudio2/bsxaudio2datasrc.h"
#include "bsaudio/xaudio2/rifffileutils.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<BSXAudio2DataSrc const *>(BSXAudio2DataSrc const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BSXAudio2DataSrc const *>(BSXAudio2DataSrc const *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSXAudio2DataSrc const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSXAudio2DataSrc::StreamPacket *, BSTSmallArrayHeapAllocator<32>>::ConstructItems<BSXAudio2DataSrc::StreamPacket *const &>(unsigned int, unsigned int, BSXAudio2DataSrc::StreamPacket *const &);
template void BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::ConstructItems<BSXAudio2DataSrc::StreamPacket *const &>(unsigned int, unsigned int, BSXAudio2DataSrc::StreamPacket *const &);
template void BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSXAudio2StreamEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSXAudio2StreamEvent> *const &);
template void BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::ConstructItems<BSResource::ID const &>(unsigned int, unsigned int, BSResource::ID const &);
template unsigned int Find<BSTEventSink<BSXAudio2StreamEvent> *, ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent> *, BSTEventSink<BSXAudio2StreamEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSXAudio2StreamEvent> *>(BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSXAudio2StreamEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent> *, BSTEventSink<BSXAudio2StreamEvent> *> const &);
template unsigned int Find<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSXAudio2StreamEvent> *>(BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSXAudio2StreamEvent> *const &);
template void BSAudioDataSrc<BSXAudio2DataSrc>::ForEachExt<BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder>(BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder &);
template void BSAudioDataSrc<BSXAudio2DataSrc>::ForEachExt<BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder>(BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSResource::AsyncStream::PacketAlignedBuffer *>(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *&) const;
template bool IsInArray<BSTEventSink<BSXAudio2StreamEvent> *, ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent> *, BSTEventSink<BSXAudio2StreamEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSXAudio2StreamEvent> *>(BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSXAudio2StreamEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent> *, BSTEventSink<BSXAudio2StreamEvent> *> const &);
template bool IsInArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSXAudio2StreamEvent> *>(BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSXAudio2StreamEvent> *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &)>(void (&)(BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSAudioDataSrc<BSXAudio2DataSrc>::BSAudioDataSrc();
template BSTArray<BSXAudio2DataSrc::StreamPacket *, BSTSmallArrayHeapAllocator<32>>::BSTArray();
template BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<36> *);
template BSTArrayConstIterator<BSTEventSink<BSXAudio2StreamEvent> *>::BSTArrayConstIterator(BSTEventSink<BSXAudio2StreamEvent> *const *);
template BSTArrayConstIterator<BSResource::ID>::BSTArrayConstIterator(BSResource::ID const *);
template BSTArrayIterator<BSTEventSink<BSXAudio2StreamEvent> *>::BSTArrayIterator(BSTEventSink<BSXAudio2StreamEvent> **);
template BSTDefaultScatterTable<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>::BSTDefaultScatterTable();
template BSTEventSource<BSXAudio2StreamEvent>::BSTEventSource();
template BSTHashMap<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, BSTDefaultScatterTable<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>>>::BSTHashMapBase();
template BSTScatterTable<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>::BSTScatterTableDefaultKVStorage(BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &);
template BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *, BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSmallArray<BSXAudio2DataSrc::StreamPacket *, 4>::BSTSmallArray();
template BSTSmallArray<BSResource::ID, 3>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<36>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSResource::AsyncStream *);
template BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder, BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>>::StreamFinder(BSResource::ID const &, BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount> &);
template BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::StreamFinder(BSResource::ID const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &);
template BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder::AsyncStreamFinder(BSResource::ID const &, BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount> &);
template BSAudioDataSrc<BSXAudio2DataSrc>::SupportedAudioExtension::SupportedAudioExtension(char const *);
template BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder::SyncStreamFinder(BSResource::ID const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &);
template BSAudioDataSrc<BSXAudio2DataSrc>::~BSAudioDataSrc();
template BSTArray<BSXAudio2DataSrc::StreamPacket *, BSTSmallArrayHeapAllocator<32>>::~BSTArray();
template BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSTEventSink<BSXAudio2StreamEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSResource::ID>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSXAudio2StreamEvent> *>::~BSTArrayIterator();
template BSTDefaultScatterTable<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>::~BSTDefaultScatterTable();
template BSTEventSource<BSXAudio2StreamEvent>::~BSTEventSource();
template BSTHashMap<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, BSTDefaultScatterTable<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>>>::~BSTHashMapBase();
template BSTScatterTable<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSResource::AsyncStream *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSResource::AsyncStream::PacketAlignedBuffer *const &);
template bool BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSResource::AsyncStream const *) const;
template bool BSTArrayConstIterator<BSTEventSink<BSXAudio2StreamEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSXAudio2StreamEvent> *> const &) const;
template bool BSTArrayConstIterator<BSResource::ID>::operator!=(BSTArrayConstIterator<BSResource::ID> const &) const;
template bool BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSResource::AsyncStream const *) const;
template BSXAudio2DataSrc::StreamPacket *const & BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSXAudio2StreamEvent> *const & BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSResource::AsyncStream * BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSResource::ID const & BSTArrayConstIterator<BSResource::ID>::operator*() const;
template BSTEventSink<BSXAudio2StreamEvent> *& BSTArrayIterator<BSTEventSink<BSXAudio2StreamEvent> *>::operator*() const;
template BSTArrayConstIterator<BSResource::ID> & BSTArrayConstIterator<BSResource::ID>::operator++();
template BSTArrayIterator<BSTEventSink<BSXAudio2StreamEvent> *> & BSTArrayIterator<BSTEventSink<BSXAudio2StreamEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSXAudio2StreamEvent> *, BSTEventSink<BSXAudio2StreamEvent> *>::operator()(BSTEventSink<BSXAudio2StreamEvent> *const &, BSTEventSink<BSXAudio2StreamEvent> *const &) const;
template BSContainer::ForEachResult BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder, BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSResource::ID const &);
template BSContainer::ForEachResult BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSResource::ID const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &) const;
template BSResource::AsyncStream * BSTSmartPointerIntrusiveRefCount<BSResource::AsyncStream>::Acquire(BSResource::AsyncStream *);
template unsigned int BSTArray<BSXAudio2DataSrc::StreamPacket *, BSTSmallArrayHeapAllocator<32>>::Add(BSXAudio2DataSrc::StreamPacket *const &);
template unsigned int BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSXAudio2StreamEvent> *const &);
template unsigned int BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::Add(BSResource::ID const &);
template unsigned int BSTArray<BSXAudio2DataSrc::StreamPacket *, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<36>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSXAudio2DataSrc::StreamPacket *, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *, BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<36>::Deallocate();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSXAudio2DataSrc::StreamPacket *, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, BSTDefaultScatterTable<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>>>::GetAt(BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *&) const;
template BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSXAudio2DataSrc const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *&) const;
template BSXAudio2DataSrc::StreamPacket *& BSTArray<BSXAudio2DataSrc::StreamPacket *, BSTSmallArrayHeapAllocator<32>>::GetLast();
template BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *);
template BSResource::ErrorCode BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder::GetStream(BSResource::ID const &, BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount> &);
template BSResource::ErrorCode BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder::GetStream(BSResource::ID const &, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> &);
template unsigned int BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>::Hash(BSXAudio2DataSrc const *const &) const;
template BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::Insert(unsigned int, BSXAudio2DataSrc::StreamPacket *const &);
template bool BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &);
template void BSTEventSource<BSXAudio2StreamEvent>::Notify(BSXAudio2StreamEvent const &);
template struct Emit<bool (BSXAudio2DataSrc::StreamPacket::*)(), &BSXAudio2DataSrc::StreamPacket::PerformRelease>;
template unsigned int BSTSmallArrayHeapAllocator<36>::QAllocSize() const;
template BSTSmallArray<BSResource::ID, 3> const & BSAudioDataSrc<BSXAudio2DataSrc>::QAudioExtensions();
template BSTSmallArray<BSResource::ID, 3> & BSAudioDataSrc<BSXAudio2DataSrc>::QAudioExtensionsInstance();
template void * BSTSmallArrayHeapAllocator<36>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<36>::QBuffer() const;
template unsigned int BSAudioDataSrc<BSXAudio2DataSrc>::SupportedAudioExtension::QExt() const;
template bool BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder, BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>>::QFound() const;
template bool BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::QFound() const;
template unsigned int BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder, BSTSmartPointer<BSResource::AsyncStream, ::BSTSmartPointerIntrusiveRefCount>>::QFoundExt() const;
template unsigned int BSAudioDataSrc<BSXAudio2DataSrc>::StreamFinder<BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder, BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>>::QFoundExt() const;
template struct Emit<bool (BSXAudio2DataSrc::StreamPacket::*)() const, &BSXAudio2DataSrc::StreamPacket::QInFlight>;
template BSXAudio2DataSrc const *const & BSTScatterTableDefaultKVStorage<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>::QKey() const;
template BSXAudio2DataSrc const *const & BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSResource::AsyncStream::PacketAlignedBuffer *const & BSTScatterTableDefaultKVStorage<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>::QValue() const;
template BSResource::AsyncStream::PacketAlignedBuffer *const & BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<36>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BSXAudio2StreamEvent>::RegisterSink(BSTEventSink<BSXAudio2StreamEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, BSTDefaultScatterTable<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>>>::Remove(BSXAudio2DataSrc const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSXAudio2DataSrc const *const &);
template void BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(BSXAudio2DataSrc const *const &);
template void BSTArray<BSXAudio2DataSrc::StreamPacket *, BSTSmallArrayHeapAllocator<32>>::RemoveLast();
template bool BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, BSTDefaultScatterTable<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>>>::SetAt(BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSXAudio2DataSrc const *const &, BSResource::AsyncStream::PacketAlignedBuffer *const &);
template struct Emit<void (BSXAudio2DataSrc::StreamPacket::*)(bool), &BSXAudio2DataSrc::StreamPacket::SetInFlight>;
template struct Emit<void (BSXAudio2DataSrc::StreamPacket::*)(bool), &BSXAudio2DataSrc::StreamPacket::SetLastPacket>;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *>::SetValue(BSResource::AsyncStream::PacketAlignedBuffer *const &);
template void BSTScatterTableEntry<BSXAudio2DataSrc const *, BSResource::AsyncStream::PacketAlignedBuffer *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSResource::AsyncStream::PacketAlignedBuffer *const &);
template void BSTEventSource<BSXAudio2StreamEvent>::UnregisterSink(BSTEventSink<BSXAudio2StreamEvent> *);
template BSTArrayIterator<BSTEventSink<BSXAudio2StreamEvent> *> BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::begin() const;
template BSTArrayIterator<BSTEventSink<BSXAudio2StreamEvent> *> BSTArray<BSTEventSink<BSXAudio2StreamEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::end() const;

#ifdef BETAVERSION
template struct Emit<bool (BSAudioDataSrcBase::*)() const, &BSAudioDataSrcBase::QIsSample>;
template struct Emit<bool (BSAudioDataSrcBase::*)() const, &BSAudioDataSrcBase::QIsStream>;
template struct Emit<void (BSAudioDataSrcBase::*)(), &BSAudioDataSrcBase::SetAsSample>;
template struct Emit<void (BSAudioDataSrcBase::*)(), &BSAudioDataSrcBase::SetAsStream>;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, void * a0, unsigned int a1) { ::new (p) BSResource::AsyncStream::PacketAlignedBuffer(a0, a1); }
void EmitCall2(void *p) { ::new (p) BSResource::AsyncStream::PacketAlignedBuffer(); }
void EmitCall3(void *p) { ::new (p) BSXAudio2DataSrc::StreamPacket(); }
void EmitCall4(void *p) { ::new (p) BSXAudio2DataSrc::XAud2SoundBuffer(); }
#ifdef BETAVERSION
void EmitCall5(BSAudioDataSrcBase *p) { p->BSAudioDataSrcBase::~BSAudioDataSrcBase(); }
#endif
#pragma inline_depth()
