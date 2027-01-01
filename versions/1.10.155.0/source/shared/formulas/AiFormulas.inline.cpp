// The inline functions and templates of headers that the original's compiler wrote out for AiFormulas.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) TESClass;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatmathutilities.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formulas/aiformulas.local.h"
#include "shared/tesforms/character/tesclass.h"

template Actor const * BSBetaDyncast<Actor const *, ActorValueOwner const *>(ActorValueOwner const *);
template void QuickSort<FollowerDist, BSScrapArrayAllocator>(BSTArray<FollowerDist, BSScrapArrayAllocator> &);
template BSScrapArray<FollowerDist>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<FollowerDist, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<FollowerDist, BSScrapArrayAllocator>::~BSTArray();
template FollowerDist & BSTArray<FollowerDist, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<FollowerDist, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<FollowerDist, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<FollowerDist, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template ExtraFollower::FollowerInfo const & BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<FollowerDist, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<FollowerDist, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<FollowerDist, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTArray<FollowerDist, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
