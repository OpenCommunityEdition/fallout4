// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorFlight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/bspathinggoal.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template BSScrapArray<BSPathingGoal>::BSScrapArray<BSPathingGoal>();
template BSTArray<BSPathingGoal, BSScrapArrayAllocator>::BSTArray<BSPathingGoal, BSScrapArrayAllocator>();
template unsigned int BSTArray<BSPathingGoal, BSScrapArrayAllocator>::AddUninitialized();
template NiPoint3 const & BSTArray<NiPoint3, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
