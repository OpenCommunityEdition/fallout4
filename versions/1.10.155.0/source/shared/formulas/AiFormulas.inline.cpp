// The inline functions and templates of headers that the original's compiler wrote out for AiFormulas.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) TESClass;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "shared/ai/actorvalue.h"
#include "shared/formulas/aiformulas.local.h"
#include "shared/tesforms/character/tesclass.h"

template BSScrapArray<FollowerDist>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<FollowerDist, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<FollowerDist, BSScrapArrayAllocator>::~BSTArray<FollowerDist, BSScrapArrayAllocator>();
template FollowerDist & BSTArray<FollowerDist, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<FollowerDist, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<FollowerDist, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<FollowerDist, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<FollowerDist, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<FollowerDist, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<FollowerDist, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTArray<FollowerDist, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
