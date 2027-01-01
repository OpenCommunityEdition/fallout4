// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureStayAway.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bspathfinding/bspathingavoidnode.h"

template BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>();
template BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::~BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>();
template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
