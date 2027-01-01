// The inline functions and templates of headers that the original's compiler wrote out for MovementNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/movementnode.h"
#include "bssystem/bstsmartpointer.h"
#endif

#ifdef BETAVERSION
template bool BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>::operator==<MovementNode, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::ConstructItems<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>, BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>> const &, BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::BSTArray(BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>> const &);
template BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>();
template BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> const *);
template BSTSmallArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, 1>::BSTSmallArray(BSTSmallArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, 1> const &);
template BSTSmallArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, 1>::BSTSmallArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, 1>();
template BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::~BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>();
template BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>>();
template bool BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>> const &) const;
template BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::Add(BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template void BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::InitialReserve(unsigned int);
template void BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::Remove(unsigned int, unsigned int);
template BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::begin() const;
template BSTArrayConstIterator<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<MovementNode, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::end() const;
#endif
