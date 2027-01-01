// The inline functions and templates of headers that the original's compiler wrote out for MovementAvoidBoxManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MovementAvoidBoxQuery;

#include <new>
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bspathfinding/movementavoidboxmanager.local.h"
#include "bspathfinding/movementavoidboxquery.h"
#include "bspathfinding/movementavoidboxresultsignal.h"

template BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::BSTArray();
template BSTSingletonSDM<MovementAvoidBoxManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<MovementAvoidBoxManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>::~BSTSingletonSDMOpStaticBuffer();
template MovementAvoidBoxOperation & BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::operator[](unsigned int);
template MovementAvoidBoxOperation const & BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) MovementAvoidBoxResultSignal::Result(); }
#pragma inline_depth()
