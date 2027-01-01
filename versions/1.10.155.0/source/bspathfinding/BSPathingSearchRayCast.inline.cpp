// The inline functions and templates of headers that the original's compiler wrote out for BSPathingSearchRayCast.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkPickData;
class __declspec(dllexport) BSPathingRequest;

#include <xmmintrin.h>
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagejump.h"
#include "bssystem/bstsmartpointer.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageJump *);
template unsigned int BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::Add<BSPathingLocation>(BSPathingLocation);
template unsigned int BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::Add<BSPathingLocation, BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>>(BSPathingLocation, BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>);
template void ArrayReverse<BSPathingNode, BSTSmallArrayHeapAllocator<576>>(BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>> &, unsigned int, unsigned int);
template void BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::ConstructItems<BSPathingLocation>(unsigned int, unsigned int, BSPathingLocation);
template void BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::ConstructItems<BSPathingLocation, BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>>(unsigned int, unsigned int, BSPathingLocation, BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>);
template void Reverse<BSPathingNode, BSTSmallArrayHeapAllocator<576>>(BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>> &);
template BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<576> *);
template BSTSmallArray<BSPathingNode, 8>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<576>::BSTSmallArrayHeapAllocator();
template BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576>>::~BSTArrayAllocatorFunctor();
template BSNavmeshEdgeLocation const & BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template MovementMessageJump * BSTSmartPointerIntrusiveRefCount<MovementMessageJump>::Acquire(MovementMessageJump *);
template unsigned int BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<576>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<576>::Deallocate();
template void BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::DestructItems(unsigned int, unsigned int);
template BSNavmeshEdgeLocation & BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::GetFirst();
template void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<576>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<576>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<576>::QBuffer() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<576>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSPathingNode, 72>::Swap(BSPathingNode *, BSPathingNode *);
template BSTArrayConstIterator<BSPathingNode> BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::begin() const;
template BSTArrayConstIterator<BSPathingNode> BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576>>::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(BSTArray<BSPathingNode, BSTArrayHeapAllocator> &) const;
#endif
