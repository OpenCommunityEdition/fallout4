// The inline functions and templates of headers that the original's compiler wrote out for AimModelPlayerComponent.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3A;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<96> *);
template BSTSmallArrayHeapAllocator<96>::BSTSmallArrayHeapAllocator<96>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<96>::Allocate(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<96>::Deallocate();
template unsigned int BSTSmallArrayHeapAllocator<96>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<96>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<96>::QBuffer() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<96>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
