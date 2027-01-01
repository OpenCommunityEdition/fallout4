// The inline functions and templates of headers that the original's compiler wrote out for BGSCompoundSoundDef.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsaudio/bsaudio.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"

template void BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::ConstructItems<BSAudioMonitor::Request const &>(unsigned int, unsigned int, BSAudioMonitor::Request const &);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<24> *);
template BSTArrayConstIterator<BSAudioMonitor::Request>::BSTArrayConstIterator(BSAudioMonitor::Request const *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>>();
template BSTArrayConstIterator<BSAudioMonitor::Request>::~BSTArrayConstIterator<BSAudioMonitor::Request>();
template bool BSTArrayConstIterator<BSAudioMonitor::Request>::operator!=(BSTArrayConstIterator<BSAudioMonitor::Request> const &) const;
template BSAudioMonitor::Request & BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template BSAudioMonitor::Request const & BSTArrayConstIterator<BSAudioMonitor::Request>::operator*() const;
template BSTArrayConstIterator<BSAudioMonitor::Request> & BSTArrayConstIterator<BSAudioMonitor::Request>::operator++();
template unsigned int BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::Add(BSAudioMonitor::Request const &);
template unsigned int BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<24>::Allocate(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>>::Deallocate() const;
template unsigned int BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<24>::QAllocSize() const;
template void const * BSTSmallArrayHeapAllocator<24>::QBuffer() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<24>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::SetAllocSize(unsigned int);
template bool BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::SetSize(unsigned int);
template BSTArrayConstIterator<BSAudioMonitor::Request> BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::begin() const;
template BSTArrayConstIterator<BSAudioMonitor::Request> BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::end() const;
