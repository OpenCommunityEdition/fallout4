// The inline functions and templates of headers that the original's compiler wrote out for DebugTextPathing.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#endif

#ifdef BETAVERSION
template unsigned int ArrayPartitionRecursive<BSPathManager::PathBuiltDebugStruct, __int64 (BSPathManager::PathBuiltDebugStruct const &, BSPathManager::PathBuiltDebugStruct const &), BSScrapArrayAllocator>(BSTArray<BSPathManager::PathBuiltDebugStruct, BSScrapArrayAllocator> &, __int64 (&)(BSPathManager::PathBuiltDebugStruct const &, BSPathManager::PathBuiltDebugStruct const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSPathManager::PathBuiltDebugStruct, __int64 (BSPathManager::PathBuiltDebugStruct const &, BSPathManager::PathBuiltDebugStruct const &), BSScrapArrayAllocator>(BSTArray<BSPathManager::PathBuiltDebugStruct, BSScrapArrayAllocator> &, __int64 (&)(BSPathManager::PathBuiltDebugStruct const &, BSPathManager::PathBuiltDebugStruct const &), unsigned int, unsigned int);
template void QuickSort<BSPathManager::PathBuiltDebugStruct, __int64 (BSPathManager::PathBuiltDebugStruct const &, BSPathManager::PathBuiltDebugStruct const &), BSScrapArrayAllocator>(BSTArray<BSPathManager::PathBuiltDebugStruct, BSScrapArrayAllocator> &, __int64 (&)(BSPathManager::PathBuiltDebugStruct const &, BSPathManager::PathBuiltDebugStruct const &));
template BSScrapArray<BSPathManager::PathBuiltDebugStruct>::BSScrapArray();
template BSTArray<BSPathManager::PathBuiltDebugStruct, BSScrapArrayAllocator>::BSTArray();
template BSPathManager::PathBuiltDebugStruct & BSTArray<BSPathManager::PathBuiltDebugStruct, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSPathManager::PathBuiltDebugStruct, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSPathManager::PathBuiltDebugStruct, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSPathManager::PathBuiltDebugStruct, 32>::Swap(BSPathManager::PathBuiltDebugStruct *, BSPathManager::PathBuiltDebugStruct *);
#endif
