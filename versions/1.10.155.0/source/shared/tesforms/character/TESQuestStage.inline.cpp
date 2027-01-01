// The inline functions and templates of headers that the original's compiler wrote out for TESQuestStage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) QUEST_STAGE_DATA;
class __declspec(dllexport) TESQuest;
class __declspec(dllexport) TESQuestStageItem;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/tesqueststage.local.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#endif

template BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(StageItemFinishedCallback *);
template void BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::ConstructItems<TESQuestStageItem *const &>(unsigned int, unsigned int, TESQuestStageItem *const &);
template unsigned int Find<TESQuestStageItem *, ArrayEqualFunctor<TESQuestStageItem *, TESQuestStageItem *>, BSTArrayHeapAllocator, TESQuestStageItem *>(BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator> const &, TESQuestStageItem *const &, unsigned int, ArrayEqualFunctor<TESQuestStageItem *, TESQuestStageItem *> const &);
template bool TESFile::GetChunkDataStruct<QUEST_STAGE_DATA>(QUEST_STAGE_DATA &);
template bool TESFile::GetChunkDataStruct<QUEST_STAGE_DATA_OLD>(QUEST_STAGE_DATA_OLD &);
template BSStorageDefs::ErrorCode BSStorage::Read<unsigned char>(unsigned char &) const;
template bool RemoveFirstEqual<TESQuestStageItem *, ArrayEqualFunctor<TESQuestStageItem *, TESQuestStageItem *>, BSTArrayHeapAllocator, TESQuestStageItem *>(BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator> &, TESQuestStageItem *const &, ArrayEqualFunctor<TESQuestStageItem *, TESQuestStageItem *> const &);
template bool RemoveFirstEqual<TESQuestStageItem *, BSTArrayHeapAllocator, TESQuestStageItem *>(BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator> &, TESQuestStageItem *const &);
template BSStorageDefs::ErrorCode BSStorage::Write<unsigned char>(unsigned char);
template void BSStorageDefs::StreamBuffer::Write<unsigned char>(unsigned char);
template BSContainer::ArrayElementDeleter<TESQuestStageItem>::ArrayElementDeleter();
template BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayIterator<TESQuestStageItem *>::BSTArrayIterator(TESQuestStageItem **);
template REFREventCallbacks::ConcreteEventCallbackFactory<StageItemFinishedCallback>::ConcreteEventCallbackFactory(char const *);
template BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayIterator<TESQuestStageItem *>::~BSTArrayIterator();
template REFREventCallbacks::ConcreteEventCallbackFactory<StageItemFinishedCallback>::~ConcreteEventCallbackFactory();
template TESQuestStageItem *const & BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESQuestStageItem *& BSTArrayIterator<TESQuestStageItem *>::operator*() const;
template BSTArrayIterator<TESQuestStageItem *> & BSTArrayIterator<TESQuestStageItem *>::operator++();
template bool ArrayEqualFunctor<TESQuestStageItem *, TESQuestStageItem *>::operator()(TESQuestStageItem *const &, TESQuestStageItem *const &) const;
template unsigned int BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::Add(TESQuestStageItem *const &);
template unsigned int BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template char const * REFREventCallbacks::ConcreteEventCallbackFactory<StageItemFinishedCallback>::GetCallbackType() const;
template REFREventCallbacks::IEventCallbackFactory * REFREventCallbacks::ConcreteEventCallbackFactory<StageItemFinishedCallback>::GetNext() const;
template void BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void REFREventCallbacks::ConcreteEventCallbackFactory<StageItemFinishedCallback>::SetNext(REFREventCallbacks::IEventCallbackFactory *);
template BSTArrayIterator<TESQuestStageItem *> BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESQuestStageItem *> BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void ClearArray<TESQuestStageItem, BSTArrayHeapAllocator>(BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator> &, bool);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<TESQuestStageItem>::operator()(TESQuestStageItem *);
#endif
