// The inline functions and templates of headers that the original's compiler wrote out for QueuedFiles.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/queuedfiles.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>();
template BSTSmallArray<NiPointer<QueuedFile>, 5>::BSTSmallArray<NiPointer<QueuedFile>, 5>();
template unsigned int BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::AddUninitialized();
template NiPointer<QueuedFile> const & BSTArray<NiPointer<QueuedFile>, BSTSmallArrayHeapAllocator<40>>::GetAt(unsigned int) const;
