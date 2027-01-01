// The inline functions and templates of headers that the original's compiler wrote out for SubtitleManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) HUDSubtitleDisplayData;
struct __declspec(dllexport) SubtitleInfo;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/interface/subtitlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesnpc.h"

template void ArrayQuickSortRecursive<SubtitleInfo, SubtitleManager, BSTArrayHeapAllocator>(BSTArray<SubtitleInfo, BSTArrayHeapAllocator> &, SubtitleManager const &, unsigned int, unsigned int);
template TESNPC * BSBetaDyncast<TESNPC *, TESActorBase *>(TESActorBase *);
template void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::ConstructItems<SubtitleInfo const &>(unsigned int, unsigned int, SubtitleInfo const &);
template void QuickSort<SubtitleInfo, SubtitleManager, BSTArrayHeapAllocator>(BSTArray<SubtitleInfo, BSTArrayHeapAllocator> &, SubtitleManager const &);
template BSTArrayConstIterator<SubtitleInfo>::BSTArrayConstIterator(SubtitleInfo const *);
template BSTArrayConstIterator<SubtitleInfo>::BSTArrayConstIterator(BSTArrayConstIterator<SubtitleInfo> const &);
template BSTArrayIterator<SubtitleInfo>::BSTArrayIterator(SubtitleInfo *);
template BSTArrayIterator<SubtitleInfo>::BSTArrayIterator(BSTArrayIterator<SubtitleInfo> const &);
template BSTArrayConstIterator<SubtitleInfo>::~BSTArrayConstIterator();
template BSTArrayIterator<SubtitleInfo>::~BSTArrayIterator();
template BSTArrayIterator<SubtitleInfo> const & BSTArrayIterator<SubtitleInfo>::operator=(BSTArrayIterator<SubtitleInfo> const &);
template bool BSTArrayConstIterator<SubtitleInfo>::operator!=(BSTArrayConstIterator<SubtitleInfo> const &) const;
template SubtitleInfo & BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template SubtitleInfo & BSTArrayIterator<SubtitleInfo>::operator*() const;
template BSTArrayIterator<SubtitleInfo> & BSTArrayIterator<SubtitleInfo>::operator++();
template unsigned int BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::Add(SubtitleInfo const &);
template unsigned int BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTValueEventSource<HUDSubtitleDisplayEvent>::ClearValueIfHasValue();
template unsigned int BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<SubtitleInfo>);
template bool BSTOptional<HUDSubtitleDisplayData>::IsEqualValue(HUDSubtitleDisplayData const &) const;
template void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<SubtitleInfo>);
template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<SubtitleInfo>);
template void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTOptional<HUDSubtitleDisplayData>::SetValueIfDifferent(HUDSubtitleDisplayData const &);
template bool BSTValueEventSource<HUDSubtitleDisplayEvent>::SetValueIfDifferent(HUDSubtitleDisplayData const &);
template void BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<SubtitleInfo, 32>::Swap(SubtitleInfo *, SubtitleInfo *);
template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::end();
