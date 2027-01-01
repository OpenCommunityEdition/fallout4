// The inline functions and templates of headers that the original's compiler wrote out for QueuedFiles.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/queuedfiles.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template void BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::ConstructItems<NiPointer<QueuedFile> const &>(unsigned int, unsigned int, NiPointer<QueuedFile> const &);
template BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::BSTArray();
template BSTSmallArray<NiPointer<QueuedFile>, 5>::BSTSmallArray();
template BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::~BSTArray();
template unsigned int BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::Add(NiPointer<QueuedFile> const &);
template unsigned int BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::AddUninitialized();
template void BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::Clear(bool);
template void BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::DestructItems(unsigned int, unsigned int);
template NiPointer<QueuedFile> const & BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::GetAt(unsigned int) const;
