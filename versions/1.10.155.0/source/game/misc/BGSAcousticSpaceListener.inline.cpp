// The inline functions and templates of headers that the original's compiler wrote out for BGSAcousticSpaceListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/misc/bgsacousticspacelistener.local.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::BSTArray();
template BSTArrayConstIterator<ASpaceRefData>::BSTArrayConstIterator(ASpaceRefData const *);
template BSTArrayConstIterator<ASpaceRefData>::BSTArrayConstIterator(BSTArrayConstIterator<ASpaceRefData> const &);
template BSTArrayIterator<ASpaceRefData>::BSTArrayIterator(ASpaceRefData *);
template BSTArrayIterator<ASpaceRefData>::BSTArrayIterator(BSTArrayIterator<ASpaceRefData> const &);
template BSTSmallArray<ASpaceRefData, 8>::BSTSmallArray();
template BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::~BSTArray();
template BSTArrayConstIterator<ASpaceRefData>::~BSTArrayConstIterator();
template BSTArrayIterator<ASpaceRefData>::~BSTArrayIterator();
template BSTArrayIterator<ASpaceRefData> const & BSTArrayIterator<ASpaceRefData>::operator=(BSTArrayIterator<ASpaceRefData> const &);
template bool BSTArrayConstIterator<ASpaceRefData>::operator!=(BSTArrayConstIterator<ASpaceRefData> const &) const;
template ASpaceRefData & BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::operator[](unsigned int);
template ASpaceRefData const & BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::operator[](unsigned int) const;
template ASpaceRefData & BSTArrayIterator<ASpaceRefData>::operator*() const;
template BSTArrayIterator<ASpaceRefData> & BSTArrayIterator<ASpaceRefData>::operator++();
template unsigned int BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();
template void BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::GetIndex(BSTArrayIterator<ASpaceRefData>);
template ASpaceRefData & BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::GetLast();
template void BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<ASpaceRefData> BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::RemoveAt(BSTArrayIterator<ASpaceRefData>);
template BSTArrayIterator<ASpaceRefData> BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::RemoveFast(BSTArrayIterator<ASpaceRefData>);
template void BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::SetSize(unsigned int);
template BSTArrayIterator<ASpaceRefData> BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::begin();
template BSTArrayIterator<ASpaceRefData> BSTArray<ASpaceRefData, BSTSmallArrayHeapAllocator<64>>::end();
