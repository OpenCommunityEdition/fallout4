// The inline functions and templates of headers that the original's compiler wrote out for bhkCharProxyController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;

#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcharactercollisionhandler.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"

template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<160> *);
template BSTSmallArrayHeapAllocator<160>::BSTSmallArrayHeapAllocator<160>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<160>::Allocate(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<160>::Deallocate();
template unsigned int BSTSmallArrayHeapAllocator<160>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<160>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<160>::QBuffer() const;
template bool BSTSingletonExplicit<bhkCharacterCollisionHandler>::QInitialized();
template bhkCharacterCollisionHandler & BSTSingletonExplicit<bhkCharacterCollisionHandler>::QInstance();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<160>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
