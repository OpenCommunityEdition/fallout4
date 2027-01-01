// The inline functions and templates of headers that the original's compiler wrote out for CellOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) PlayerCharacter;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/playercharacter.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/world/tesobjectcell.h"
#endif

#ifdef BETAVERSION
template unsigned int Find<TESObjectCELL *, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *>, BSTObjectArenaScrapAlloc, TESObjectCELL *, 8>(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8> const &, TESObjectCELL *const &, ArrayEqualFunctor<TESObjectCELL *, TESObjectCELL *> const &);
template unsigned int Find<TESObjectCELL *, BSTObjectArenaScrapAlloc, TESObjectCELL *, 8>(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8> const &, TESObjectCELL *const &);
template BSTPoint2<float, BSTPointDefaultOps<float>> && std::move<BSTPoint2<float, BSTPointDefaultOps<float>> &>(BSTPoint2<float, BSTPointDefaultOps<float>> &);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::BSTObjectArena();
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator::Iterator(TESObjectCELL **, BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Page *);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator::Iterator(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator const &);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Page::Page(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Page **&);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::~BSTObjectArena();
template bool BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator::operator==(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator const &) const;
template bool BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator::operator!=(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator const &) const;
template TESObjectCELL *& BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator::operator*();
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator & BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator::operator++();
template unsigned int BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::Add(BSTPoint2<float, BSTPointDefaultOps<float>> &&);
template unsigned int BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Add(TESObjectCELL *const &);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Begin() const;
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Clear(bool);
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::ClearFront(bool);
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::End() const;
template char const * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::PageEnd(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Page const *);
template TESObjectCELL *const * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::PageEndT(BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Page const *);
template bool BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::QEmpty() const;
template unsigned int BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::QSize() const;
template void BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::RemoveHeadPage(bool);
template void * BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Reserve();
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::begin() const;
template BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::Iterator BSTObjectArena<TESObjectCELL *, BSTObjectArenaScrapAlloc, 8>::end() const;
#endif
