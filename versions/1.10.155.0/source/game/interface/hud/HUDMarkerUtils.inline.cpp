// The inline functions and templates of headers that the original's compiler wrote out for HUDMarkerUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) QuestMenuUtils;
class __declspec(dllexport) TESQuestTarget;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "game/interface/hud/hudmarkerutils.h"
#include "game/interface/questmenuutils.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquesttarget.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int ArrayPartitionRecursive<unsigned int, CompassLocationComparator, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> &, CompassLocationComparator const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<unsigned int, CompassLocationComparator, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> &, CompassLocationComparator const &, unsigned int, unsigned int);
template void QuickSort<unsigned int, CompassLocationComparator, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> &, CompassLocationComparator const &);
template HUDMarkerData && std::move<HUDMarkerData &>(HUDMarkerData &);
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::BSTObjectArena();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Page::Page(BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Page **&);
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::~BSTObjectArena();
template unsigned int BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Add(HUDMarkerData &&);
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Clear(bool);
template bool BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::QEmpty() const;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (PlayerCharacter::*)() const, &PlayerCharacter::QHomingTarget>;
template unsigned int BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::QSize() const;
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<unsigned int>);
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::RemoveHeadPage(bool);
template void * BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Reserve();

#ifdef BETAVERSION
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::ClearFront(bool);
#endif
