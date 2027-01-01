// The inline functions and templates of headers that the original's compiler wrote out for TESTopicInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"

template BSScrapArray<BSFixedStringCS>::BSScrapArray(unsigned int);
template BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::~BSTArray<BSFixedStringCS, BSScrapArrayAllocator>();
template BSFixedStringCS & BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::operator[](unsigned int);
template bool BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::InitialReserve(unsigned int);
