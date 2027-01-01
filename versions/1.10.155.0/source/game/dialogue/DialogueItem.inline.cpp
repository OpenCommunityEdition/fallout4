// The inline functions and templates of headers that the original's compiler wrote out for DialogueItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) DialogueResponse;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/dialogue/dialogueresponse.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template void BSSwap<TESObjectREFR *>(TESObjectREFR *&, TESObjectREFR *&);
template void BSSwap<TESQuest *>(TESQuest *&, TESQuest *&);
template void BSSwap<TESTopic *>(TESTopic *&, TESTopic *&);
template void BSSwap<TESTopicInfo *>(TESTopicInfo *&, TESTopicInfo *&);
template void BSSwap<bool>(bool &, bool &);
template void ClearArray<DialogueResponse, BSTArrayHeapAllocator>(BSTArray<DialogueResponse *, BSTArrayHeapAllocator> &, bool);
template unsigned int Find<DialogueResponse *, ArrayEqualFunctor<DialogueResponse *, DialogueResponse *>, BSTArrayHeapAllocator, DialogueResponse *>(BSTArray<DialogueResponse *, BSTArrayHeapAllocator> const &, DialogueResponse *const &, unsigned int, ArrayEqualFunctor<DialogueResponse *, DialogueResponse *> const &);
template unsigned int Find<DialogueResponse *, BSTArrayHeapAllocator, DialogueResponse *>(BSTArray<DialogueResponse *, BSTArrayHeapAllocator> const &, DialogueResponse *const &);
template BSContainer::ForEachResult BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<DialogueResponse>>(BSContainer::ArrayElementDeleter<DialogueResponse> &);
template TESTopic *&& std::move<TESTopic *&>(TESTopic *&);
template TESTopicInfo *&& std::move<TESTopicInfo *&>(TESTopicInfo *&);
template BSContainer::ArrayElementDeleter<DialogueResponse>::ArrayElementDeleter();
template BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<DialogueResponse *>::BSTArrayConstIterator(DialogueResponse *const *);
template BSTArrayIterator<DialogueResponse *>::BSTArrayIterator(DialogueResponse **);
template BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<DialogueResponse *>::~BSTArrayConstIterator();
template BSTArrayIterator<DialogueResponse *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<DialogueResponse *>::operator!=(BSTArrayConstIterator<DialogueResponse *> const &) const;
template DialogueResponse *& BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::operator[](unsigned int);
template DialogueResponse *const & BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template DialogueResponse *& BSTArrayIterator<DialogueResponse *>::operator*() const;
template BSTArrayIterator<DialogueResponse *> & BSTArrayIterator<DialogueResponse *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<DialogueResponse>::operator()(DialogueResponse *);
template bool ArrayEqualFunctor<DialogueResponse *, DialogueResponse *>::operator()(DialogueResponse *const &, DialogueResponse *const &) const;
template unsigned int BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::Add(DialogueResponse *const &);
template unsigned int BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::Swap(BSTArray<DialogueResponse *, BSTArrayHeapAllocator> &);
template BSTArrayIterator<DialogueResponse *> BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<DialogueResponse *> BSTArray<DialogueResponse *, BSTArrayHeapAllocator>::end();
