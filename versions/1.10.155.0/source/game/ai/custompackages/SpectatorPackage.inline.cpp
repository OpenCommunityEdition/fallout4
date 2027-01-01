// The inline functions and templates of headers that the original's compiler wrote out for SpectatorPackage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) SpectatorThreatInfo;
class __declspec(dllexport) SpectatorPackage;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/custompackages/spectatorpackage.h"

template BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSPathingAvoidNode & BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::operator[](unsigned int);
template SpectatorThreatInfo & BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template SpectatorThreatInfo const & BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template SpectatorThreatInfo & BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::GetFirst();
template bool BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<Actor *, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTArray<Actor *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::SetAt(unsigned int, SpectatorThreatInfo const &);

#ifdef BETAVERSION
template bool BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
#endif
