// The inline functions and templates of headers that the original's compiler wrote out for SubtitleManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) HUDSubtitleDisplayData;
struct __declspec(dllexport) SubtitleInfo;

#include "bscore/bstarray.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/interface/subtitlemanager.h"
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
template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<SubtitleInfo> BSTArray<SubtitleInfo, BSTArrayHeapAllocator>::end();
