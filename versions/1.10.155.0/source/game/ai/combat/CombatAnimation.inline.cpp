// The inline functions and templates of headers that the original's compiler wrote out for CombatAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "shared/tesforms/character/tesidleform.h"

template BSScrapArray<TESIdleForm const *>::BSScrapArray<TESIdleForm const *>();
template BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::BSTArray<TESIdleForm const *, BSScrapArrayAllocator>();
template void BSTArray<TESIdleForm const *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
