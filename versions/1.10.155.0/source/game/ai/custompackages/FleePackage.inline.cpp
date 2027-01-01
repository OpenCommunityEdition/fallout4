// The inline functions and templates of headers that the original's compiler wrote out for FleePackage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"

template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::SetAt(unsigned int, BSPathingAvoidNode const &);
template bool BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::SetSize(unsigned int);
