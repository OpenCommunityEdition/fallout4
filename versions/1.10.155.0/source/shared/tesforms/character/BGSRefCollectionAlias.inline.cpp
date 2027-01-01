// The inline functions and templates of headers that the original's compiler wrote out for BGSRefCollectionAlias.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSRefAlias;
class __declspec(dllexport) BGSRefCollectionAlias;
class __declspec(dllexport) BGSBaseAlias;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSScrapArrayAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int Find<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::BSScrapArray(unsigned int);
template BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BGSBaseAlias *const & BSTArray<BGSBaseAlias *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1> const & BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, 1>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void const * BSTSmallArrayHeapAllocator<4>::QBuffer() const;
template void BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::begin() const;
template BSTArrayConstIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmallArrayHeapAllocator<4>>::end() const;
