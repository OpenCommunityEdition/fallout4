// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenParallelTaskManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#endif

#ifdef BETAVERSION
// template void ClearArray<BGSLOSGenParallelTaskThread, BSTArrayHeapAllocator>(BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator> &, bool);
#ifndef BETAVERSION
template void BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::ConstructItems<BGSLOSGenParallelTaskThread *const &>(unsigned int, unsigned int, BGSLOSGenParallelTaskThread *const &);
#endif
#ifndef BETAVERSION
template BSContainer::ForEachResult BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSLOSGenParallelTaskThread>>(BSContainer::ArrayElementDeleter<BGSLOSGenParallelTaskThread> &);
#endif
#ifndef BETAVERSION
template BSContainer::ArrayElementDeleter<BGSLOSGenParallelTaskThread>::ArrayElementDeleter();
#endif
#ifndef BETAVERSION
template BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BGSLOSGenParallelTaskThread *>::BSTArrayConstIterator(BGSLOSGenParallelTaskThread *const *);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BGSLOSGenParallelTaskThread *>::BSTArrayIterator(BGSLOSGenParallelTaskThread **);
#endif
#ifndef BETAVERSION
template BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::~BSTArray();
#endif
#ifndef BETAVERSION
template BSTArrayConstIterator<BGSLOSGenParallelTaskThread *>::~BSTArrayConstIterator();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BGSLOSGenParallelTaskThread *>::~BSTArrayIterator();
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<BGSLOSGenParallelTaskThread *>::operator!=(BSTArrayConstIterator<BGSLOSGenParallelTaskThread *> const &) const;
#endif
#ifndef BETAVERSION
template BGSLOSGenParallelTaskThread *& BSTArrayIterator<BGSLOSGenParallelTaskThread *>::operator*() const;
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BGSLOSGenParallelTaskThread *> & BSTArrayIterator<BGSLOSGenParallelTaskThread *>::operator++();
#endif
#ifndef BETAVERSION
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSLOSGenParallelTaskThread>::operator()(BGSLOSGenParallelTaskThread *);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::Add(BGSLOSGenParallelTaskThread *const &);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::AddUninitialized();
#endif
#ifndef BETAVERSION
template void BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::Clear(bool);
#endif
#ifndef BETAVERSION
template void BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template bool BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BGSLOSGenParallelTaskThread *> BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::begin();
#endif
#ifndef BETAVERSION
template BSTArrayIterator<BGSLOSGenParallelTaskThread *> BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::end();
#endif
#endif
