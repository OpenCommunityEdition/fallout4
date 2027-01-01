// The inline functions and templates of headers that the original's compiler wrote out for MovementAvoidBoxManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bspathfinding/movementavoidboxmanager.local.h"

template BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>();
template BSTSingletonSDM<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>();
template BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>();
template BSTSingletonSDM<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>();
template BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::~BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>();
template MovementAvoidBoxOperation & BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::operator[](unsigned int);
template MovementAvoidBoxOperation const & BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
