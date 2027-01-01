// The inline functions and templates of headers that the original's compiler wrote out for CombatCoverMap.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSNavmeshEdgeHandle;
struct __declspec(dllexport) BSNavmeshTriHandle;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/combat/combatmathutilities.h"

template void BSTArray<float, BSTSmallArrayHeapAllocator<128>>::ConstructItems<float const &>(unsigned int, unsigned int, float const &);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<128>>::Add(float const &);
template unsigned int BSTArray<float, BSTSmallArrayHeapAllocator<128>>::AddUninitialized();
template void BSTArray<float, BSTSmallArrayHeapAllocator<128>>::Clear(bool);
template void BSTArray<float, BSTSmallArrayHeapAllocator<128>>::DestructItems(unsigned int, unsigned int);
