// The inline functions and templates of headers that the original's compiler wrote out for CombatPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"

template BSTArrayConstIterator<float> BSTArray<float, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<float> BSTArray<float, BSScrapArrayAllocator>::end() const;
