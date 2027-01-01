// The inline functions and templates of headers that the original's compiler wrote out for BSXAudio2DataSrc.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) Stream; }
namespace RiffFile { struct __declspec(dllexport) RiffMetaData; }
namespace BSResource { class __declspec(dllexport) AsyncStream; }

#include "bsaudio/xaudio2/rifffileutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"

template void BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::ConstructItems<BSResource::ID const &>(unsigned int, unsigned int, BSResource::ID const &);
template BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<36> *);
template BSTArrayConstIterator<BSResource::ID>::BSTArrayConstIterator(BSResource::ID const *);
template BSTSmallArray<BSResource::ID, 3>::BSTSmallArray<BSResource::ID, 3>();
template BSTSmallArrayHeapAllocator<36>::BSTSmallArrayHeapAllocator<36>();
template BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSResource::AsyncStream *);
template BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::~BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>();
template BSTArrayConstIterator<BSResource::ID>::~BSTArrayConstIterator<BSResource::ID>();
template BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::operator=(BSResource::AsyncStream *);
template bool BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::operator==(BSResource::AsyncStream const *) const;
template bool BSTArrayConstIterator<BSResource::ID>::operator!=(BSTArrayConstIterator<BSResource::ID> const &) const;
template bool BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::operator!=(BSResource::AsyncStream const *) const;
template BSResource::AsyncStream * BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSResource::ID const & BSTArrayConstIterator<BSResource::ID>::operator*() const;
template BSTArrayConstIterator<BSResource::ID> & BSTArrayConstIterator<BSResource::ID>::operator++();
template BSResource::AsyncStream * BSTSmartPointerIntrusiveRefCount<BSResource::AsyncStream>::Acquire(BSResource::AsyncStream *);
template unsigned int BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::Add(BSResource::ID const &);
template unsigned int BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<36>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<36>::Deallocate();
template void BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<36>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<36>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<36>::QBuffer() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<36>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::begin() const;
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::end() const;
