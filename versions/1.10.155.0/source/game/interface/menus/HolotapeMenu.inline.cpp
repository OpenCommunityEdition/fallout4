// The inline functions and templates of headers that the original's compiler wrote out for HolotapeMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HolotapeMenu;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/menus/holotapemenu.local.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template void BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::ConstructItems<HolotapeSaveData const &>(unsigned int, unsigned int, HolotapeSaveData const &);
template BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::BSTArray();
template BSTSingletonSDM<HolotapeDataManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::BSTSingletonSDMOpStaticBuffer();
template TMenuFactory<PipboyHolotapeMenu, g_pPipboyHolotapeMenuNameA>::TMenuFactory(void (*)());
template TMenuFactory<TerminalHolotapeMenu, g_pTerminalHolotapeMenuNameA>::TMenuFactory(void (*)());
template BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::~BSTArray();
template BSTSingletonSDM<HolotapeDataManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::~BSTSingletonSDMOpStaticBuffer();
template HolotapeSaveData & BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSSoundHandle & BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::Add(HolotapeSaveData const &);
template unsigned int BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::Clear(bool);
template IMenu * TMenuFactory<PipboyHolotapeMenu, g_pPipboyHolotapeMenuNameA>::CreateMenu(UIMessage const &);
template IMenu * TMenuFactory<TerminalHolotapeMenu, g_pTerminalHolotapeMenuNameA>::CreateMenu(UIMessage const &);
template void BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template HolotapeDataManager & BSTSingletonSDM<HolotapeDataManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template HolotapeDataManager & BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::QInstance();
template HolotapeDataManager *& BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::QInstancePtr();
