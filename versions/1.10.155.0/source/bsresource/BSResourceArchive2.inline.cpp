// The inline functions and templates of headers that the original's compiler wrote out for BSResourceArchive2.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) Stream; }
namespace BSResource { class __declspec(dllexport) StreamBase; }
namespace BSResource { class __declspec(dllexport) AsyncStream; }

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthread.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"

template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &);
template unsigned int Find<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *> const &);
template unsigned int Find<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &);
template bool IsInArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *> const &);
template bool IsInArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>(BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &);
template BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> && std::move<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &>(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &);
template BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::BSTArrayConstIterator(BSTEventSink<BSResource::ArchiveRegisteredEvent> *const *);
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::BSTArrayIterator(BSTEventSink<BSResource::ArchiveRegisteredEvent> **);
template BSTEventSource<BSResource::ArchiveRegisteredEvent>::BSTEventSource<BSResource::ArchiveRegisteredEvent>();
template BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &&);
template BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::~BSTArrayConstIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>();
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::~BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>();
template BSTEventSink<BSThreadEvent::ThreadEvent>::~BSTEventSink<BSThreadEvent::ThreadEvent>();
template BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &&);
template bool BSTArrayConstIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *> const &) const;
template BSTEventSink<BSResource::ArchiveRegisteredEvent> *const & BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSResource::ArchiveRegisteredEvent> *& BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *> & BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTEventSink<BSResource::ArchiveRegisteredEvent> *>::operator()(BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &, BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSResource::ArchiveRegisteredEvent> *const &);
template unsigned int BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::Clear(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *);
template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::InitializeRoot(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, BSResource::ID const &, unsigned __int64, unsigned __int64);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::InsertSplit(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, BSResource::ID &, unsigned __int64, unsigned int);
template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::MoveLeft(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::MoveRight(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, unsigned int, unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::MoveToNode(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, unsigned int, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, unsigned int, unsigned int);
template void BSTEventSource<BSResource::ArchiveRegisteredEvent>::Notify(BSResource::ArchiveRegisteredEvent const &);
template unsigned int BSBTreeFile::PageBasics<BSResource::ID, 4096>::QActiveCount(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *);
template unsigned int * BSBTreeFile::PageBasics<BSResource::ID, 4096>::QFlagsAddr(void *);
template unsigned int const * BSBTreeFile::PageBasics<BSResource::ID, 4096>::QFlagsAddr(void const *);
template BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const * BSBTreeFile::PageBasics<BSResource::ID, 4096>::QInteriorNode(void const *);
template unsigned int BSBTreeFile::PageBasics<BSResource::ID, 4096>::QPosForKey(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode const *, BSResource::ID const &);
template void BSTEventSource<BSResource::ArchiveRegisteredEvent>::RegisterSink(BSTEventSink<BSResource::ArchiveRegisteredEvent> *);
template void BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::SetActiveCount(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::SetAt(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, BSResource::ID const &, unsigned __int64, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::SetLeafNode(void *, unsigned int);
template void BSBTreeFile::PageBasics<BSResource::ID, 4096>::ShiftRight(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, unsigned int, unsigned int);
template bool BSBTreeFile::PageBasics<BSResource::ID, 4096>::TryInsertAt(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *, BSResource::ID const &, unsigned __int64, unsigned int);
template void BSTEventSource<BSResource::ArchiveRegisteredEvent>::UnregisterSink(BSTEventSink<BSResource::ArchiveRegisteredEvent> *);
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *> BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSResource::ArchiveRegisteredEvent> *> BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool BSBTreeFile::PageBasics<BSResource::ID, 4096>::TryOverflowLeft(BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, BSResource::ID const &, unsigned __int64, unsigned int, BSBTreeFile::PageBasics<BSResource::ID, 4096>::InteriorNode *__restrict, unsigned int);
#endif
