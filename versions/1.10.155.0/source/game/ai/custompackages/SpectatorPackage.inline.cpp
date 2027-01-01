// The inline functions and templates of headers that the original's compiler wrote out for SpectatorPackage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingAvoidNode;
class __declspec(dllexport) SpectatorThreatInfo;
class __declspec(dllexport) SpectatorPackage;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/custompackages/spectatorpackage.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSPathingAvoidNode & BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::operator[](unsigned int);
template SpectatorThreatInfo & BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template SpectatorThreatInfo const & BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template SpectatorThreatInfo & BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::GetFirst();
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (SpectatorThreatInfo::*)() const, &SpectatorThreatInfo::GetSource>;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (SpectatorThreatInfo::*)() const, &SpectatorThreatInfo::GetTarget>;
template bool BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<Actor *, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTArray<Actor *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::SetAt(unsigned int, SpectatorThreatInfo const &);
