// The inline functions and templates of headers that the original's compiler wrote out for CombatPathBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPrecisionTimer;

#include "bscore/bsprecisiontimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bsfastnavmeshhandles.h"

template BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSFastNavmeshEdgeHandle const & BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSFastNavmeshEdgeHandle const & BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::GetLast() const;
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::end() const;
