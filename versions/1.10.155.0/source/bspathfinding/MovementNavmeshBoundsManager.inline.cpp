// The inline functions and templates of headers that the original's compiler wrote out for MovementNavmeshBoundsManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/velocityobstacle.h"

template BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::~BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>();
template void BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::Clear(bool);
template void BSTSmallArrayHeapAllocator<672>::Deallocate();
template void BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::DestructItems(unsigned int, unsigned int);
template void * BSTSmallArrayHeapAllocator<672>::QBuffer();

#ifdef BETAVERSION
template unsigned int BSTSmallArrayHeapAllocator<672>::QAllocSize() const;
#endif
