// The inline functions and templates of headers that the original's compiler wrote out for MovementPathManagerAgentStaticAvoider.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MovementErrorTracker;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/movementerror.h"

template BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>();
template BSTSmallArray<BSPathingAvoidNode, 1>::BSTSmallArray<BSPathingAvoidNode, 1>();
template BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::~BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>();
template BSPathingAvoidNode & BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::operator[](unsigned int);
template BSPathingAvoidNode const & BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::operator[](unsigned int) const;
template unsigned int BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::AddUninitialized();
template void BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::Clear(bool);
template void BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::DestructItems(unsigned int, unsigned int);
template bool BSPathingStream::Trait<BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>>::Read(BSPathingStreamRead &, BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>> &);
template bool BSPathingStream::Trait<BSPathingAvoidNode>::Read(BSPathingStreamRead &, BSPathingAvoidNode &);
template bool BSPathingStream::Trait<BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>>::Write(BSPathingStreamWrite &, BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>> const &);
template bool BSPathingStream::Trait<BSPathingAvoidNode>::Write(BSPathingStreamWrite &, BSPathingAvoidNode const &);
