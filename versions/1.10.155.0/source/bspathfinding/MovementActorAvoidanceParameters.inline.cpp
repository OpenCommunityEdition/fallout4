// The inline functions and templates of headers that the original's compiler wrote out for MovementActorAvoidanceParameters.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MovementAvoidancePriority;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementavoidancepriority.h"

template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::ConstructItems<unsigned int const &>(unsigned int, unsigned int, unsigned int const &);
template unsigned int Find<unsigned int, ArrayEqualFunctor<unsigned int, unsigned int>, BSTSmallArrayHeapAllocator<4>, unsigned int>(BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>> const &, unsigned int const &, unsigned int, ArrayEqualFunctor<unsigned int, unsigned int> const &);
template unsigned int Find<unsigned int, BSTSmallArrayHeapAllocator<4>, unsigned int>(BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>> const &, unsigned int const &);
template bool BSPathingStreamRead::ReadNumericIDArray<BSTSmallArrayHeapAllocator<4>>(BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>> &);
template bool BSPathingStreamWrite::WriteNumericIDArray<BSTSmallArrayHeapAllocator<4>>(BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>> const &);
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::BSTArray();
template BSTSmallArray<unsigned int, 1>::BSTSmallArray();
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::~BSTArray();
template unsigned int & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int);
template unsigned int const & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int) const;
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::Add(unsigned int const &);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::Clear(bool);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::QAllocSize() const;
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::SetAllocSize(unsigned int);
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::SetSize(unsigned int);
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::begin() const;
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::end() const;
