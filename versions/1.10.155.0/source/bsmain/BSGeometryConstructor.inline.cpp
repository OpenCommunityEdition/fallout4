// The inline functions and templates of headers that the original's compiler wrote out for BSGeometryConstructor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

template BSScrapArray<NiColorA>::BSScrapArray<NiColorA>();
template BSTArray<NiColorA, BSScrapArrayAllocator>::BSTArray<NiColorA, BSScrapArrayAllocator>();
template BSTArray<NiColorA, BSScrapArrayAllocator>::~BSTArray<NiColorA, BSScrapArrayAllocator>();
template NiColorA & BSTArray<NiColorA, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiColorA, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiColorA, BSScrapArrayAllocator>::SetSize(unsigned int);
