// The inline functions and templates of headers that the original's compiler wrote out for HUDMarkerUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESQuestTarget;

#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "shared/tesforms/character/tesquesttarget.h"

template HUDMarkerData && std::move<HUDMarkerData &>(HUDMarkerData &);
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>();
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Page::Page(BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Page **&);
template BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::~BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>();
template unsigned int BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Add(HUDMarkerData &&);
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Clear(bool);
template bool BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::QEmpty() const;
template unsigned int BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::QSize() const;
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<unsigned int>);
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::RemoveHeadPage(bool);
template void * BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::Reserve();

#ifdef BETAVERSION
template void BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48>::ClearFront(bool);
#endif
