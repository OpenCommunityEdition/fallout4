// The inline functions and templates of headers that the original's compiler wrote out for TESQuestTarget.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESQuestTarget;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingActorAttributes;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathinglockdata.h"
#include "shared/pathfinding/pathing/questpathingrequest.h"
#include "shared/pathfinding/pathing/teleportpath.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesquesttarget.h"
#ifdef BETAVERSION
#include "bscore/bscoreutils.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#endif

template BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingLockData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<QuestPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template void ClearArray<TESQuestTarget::REF_DATA, BSTArrayHeapAllocator>(BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::ConstructItems<TESQuestTarget::REF_DATA *const &>(unsigned int, unsigned int, TESQuestTarget::REF_DATA *const &);
template BSContainer::ForEachResult BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA>>(BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA> &);
template BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA>::ArrayElementDeleter();
template BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<TESQuestTarget::REF_DATA *>::BSTArrayConstIterator(BSTArrayConstIterator<TESQuestTarget::REF_DATA *> const &);
template BSTArrayIterator<TESQuestTarget::REF_DATA *>::BSTArrayIterator(TESQuestTarget::REF_DATA **);
template BSTArrayIterator<TESQuestTarget::REF_DATA *>::BSTArrayIterator(BSTArrayIterator<TESQuestTarget::REF_DATA *> const &);
template BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<PathingLockData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingLockData *);
template BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayIterator<TESQuestTarget::REF_DATA *>::~BSTArrayIterator();
template BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingLockData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTArrayIterator<TESQuestTarget::REF_DATA *> const & BSTArrayIterator<TESQuestTarget::REF_DATA *>::operator=(BSTArrayIterator<TESQuestTarget::REF_DATA *> const &);
template BSTSmartPointer<QuestPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<QuestPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=(QuestPathingRequest *);
template bool BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSActorPathingMessageQueue const *) const;
template bool BSTSmartPointer<BSActorPathingMessageQueue, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSActorPathingMessageQueue const *) const;
template TESQuestTarget::REF_DATA *& BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TeleportLink const & BSTArray<TeleportLink, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template TESQuestTarget::REF_DATA *& BSTArrayIterator<TESQuestTarget::REF_DATA *>::operator*() const;
template BSTArrayIterator<TESQuestTarget::REF_DATA *> & BSTArrayIterator<TESQuestTarget::REF_DATA *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<TESQuestTarget::REF_DATA>::operator()(TESQuestTarget::REF_DATA *);
template PathingLockData * BSTSmartPointerIntrusiveRefCount<PathingLockData>::Acquire(PathingLockData *);
template unsigned int BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::Add(TESQuestTarget::REF_DATA *const &);
template unsigned int BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<TESQuestTarget::REF_DATA *>);
template void BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTSmartPointerIntrusiveRefCount<BSPathingLockData>::Release(BSPathingLockData *);
template void BSTSmartPointerIntrusiveRefCount<PathingLockData>::Release(PathingLockData *);
template void BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<TESQuestTarget::REF_DATA *> BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<TESQuestTarget::REF_DATA *>);
template BSTArrayIterator<TESQuestTarget::REF_DATA *> BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<TESQuestTarget::REF_DATA *>);
template void BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<TESQuestTarget::REF_DATA *> BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<TESQuestTarget::REF_DATA *> BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template TESQuest * BSBetaDyncast<TESQuest *, TESForm *>(TESForm *);
template bool TESFile::GetChunkDataStructStream<QUEST_TARGET_FILEDATA>(QUEST_TARGET_FILEDATA &);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) TESQuestTarget::REF_DATA(); }
#pragma inline_depth()
