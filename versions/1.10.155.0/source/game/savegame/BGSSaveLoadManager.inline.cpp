// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstoptional.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsscript/bsscriptboundscript.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatobject.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/uiblurmanager.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadhistory.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/bgslocation.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<BGSLocation *>(BGSLocation *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSLocation *>(BGSLocation *const &, unsigned int, BSIntToType<8>);
template void ClearArray<BGSSaveLoadFileEntry, BSTArrayHeapAllocator>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::ConstructItems<BGSSaveLoadFileEntry *const &>(unsigned int, unsigned int, BGSSaveLoadFileEntry *const &);
template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::ConstructItems<BSStringT<char, -1, DynamicMemoryManagementPol> const &>(unsigned int, unsigned int, BSStringT<char, -1, DynamicMemoryManagementPol> const &);
template unsigned int Find<BGSSaveLoadFileEntry *, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *>, BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> const &, BGSSaveLoadFileEntry *const &, unsigned int, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *> const &);
template unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry *, int (BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> const &, BGSSaveLoadFileEntry *const &, int (&)(BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *));
template unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry *, int (BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> const &, BGSSaveLoadFileEntry *const &, int (&)(BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), bool &);
template BSContainer::ForEachResult BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>>(BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry> &);
template void BSTGlobalEvent::Notify<EndLoadGameEvent>(EndLoadGameEvent const &);
template void BSTGlobalEvent::Notify<SaveLoadMessageTypeEvent>(SaveLoadMessageTypeEvent const &);
template BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>::ArrayElementDeleter();
template BSScrapArray<BSStringT<char, -1, DynamicMemoryManagementPol>>::BSScrapArray(unsigned int);
template BSScrapArray<BSScript::MergedBoundScript>::BSScrapArray();
template BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::BSTArrayConstIterator(BSTEventSink<EndLoadGameEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::BSTArrayConstIterator(BSTEventSink<SaveLoadMessageTypeEvent> *const *);
template BSTArrayConstIterator<BGSSaveLoadFileEntry *>::BSTArrayConstIterator(BGSSaveLoadFileEntry *const *);
template BSTArrayConstIterator<BGSSaveLoadFileEntry *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSSaveLoadFileEntry *> const &);
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::BSTArrayIterator(BSTEventSink<EndLoadGameEvent> **);
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::BSTArrayIterator(BSTEventSink<SaveLoadMessageTypeEvent> **);
template BSTArrayIterator<BGSSaveLoadFileEntry *>::BSTArrayIterator(BGSSaveLoadFileEntry **);
template BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::BSTCommonStaticMessageQueue();
template BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>::BSTMessageQueue();
template BSTOptional<SaveLoadMessageType>::BSTOptional(SaveLoadMessageType const &);
template BSTSingletonSDM<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>();
template BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<SaveLoadMessageType>::BSTValueEvent(SaveLoadMessageType const &);
template BSTLocklessQueue::ObjMultiProdCons<BGSSaveLoadThread::AsyncRequest, 8, 0>::ObjMultiProdCons();
template BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::PtrMultiProdCons();
template hkEnum<hkCommand::PrimaryType, unsigned char>::hkEnum();
template BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSSaveLoadFileEntry *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSSaveLoadFileEntry *>::~BSTArrayIterator();
template BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::~BSTCommonStaticMessageQueue();
template BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>::~BSTMessageQueue();
template BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::~BSTSetKeyValuePolicy();
template BSTSingletonSDM<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>();
template BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTValueEvent<SaveLoadMessageType>::~BSTValueEvent();
template NiPointer<CombatObjectBase>::~NiPointer();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::~ObjQueueBase();
template void hkEnum<hkCommand::PrimaryType, unsigned char>::operator=(hkCommand::PrimaryType);
template bool BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> const &) const;
template bool BSTArrayConstIterator<BGSSaveLoadFileEntry *>::operator!=(BSTArrayConstIterator<BGSSaveLoadFileEntry *> const &) const;
template BGSSaveLoadFileEntry *const & BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSStringT<char, -1, DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>::operator()(BGSSaveLoadFileEntry *);
template unsigned int BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Add(BSStringT<char, -1, DynamicMemoryManagementPol> &&);
template void BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Add(BGSSaveLoadThread::AsyncRequest *);
template BGSSaveLoadThread::AsyncRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::AllocObject();
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Clear();
template BGSSaveLoadThread::AsyncRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::Consume();
template CombatObjectSharedSaveLoadManager * BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::Create();
template void BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::Destroy(CombatObjectSharedSaveLoadManager *);
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::FreeObject(BGSSaveLoadThread::AsyncRequest *);
template struct Emit<BGSSaveLoadHistory * (BGSSaveLoadGame::*)(), &BGSSaveLoadGame::GetHistory>;
template BGSSaveLoadFileEntry *& BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::GetLast();
template BSStringT<char, -1, DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::GetLast();
template void BSTSingletonSDM<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::InitSDM();
template bool BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Insert(unsigned int, BSStringT<char, -1, DynamicMemoryManagementPol> const &);
template bool BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTSingletonSDM<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::KillSDM();
template BGSSaveLoadThread::AsyncRequest * BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Next();
template void BSTEventSource<EndLoadGameEvent>::Notify(EndLoadGameEvent const &);
template void BSTEventSource<SaveLoadMessageTypeEvent>::Notify(SaveLoadMessageTypeEvent const &);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::Produce(BGSSaveLoadThread::AsyncRequest *);
template void * BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>::QBuffer();
template UIBlurManager & BSTSingletonSDM<UIBlurManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template UIBlurManager & BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::QInstance();
template CombatObjectSharedSaveLoadManager *& BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::QInstancePtr();
template UIBlurManager *& BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::QInstancePtr();
template BGSLocation *const & BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::QKey() const;
template struct Emit<const BSTArray<TESQuest *, BSTArrayHeapAllocator> & (BGSStoryTeller::*)(), &BGSStoryTeller::QRunningQuests>;
template BGSLocation *const & BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::QValue() const;
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::REnd();
template void BSTSmartPointerIntrusiveRefCount<BSScript::BoundScript>::Release(BSScript::BoundScript *);
template void NiPointer<CombatObjectBase>::Release(CombatObjectBase *);
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::RemoveLast();
template void BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::SetValue(BGSLocation *const &);
template void BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Sync(BSIntToType<0>);
template bool BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::TryPop(BGSSaveLoadThread::AsyncRequest &);
template bool BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::TryPush(BGSSaveLoadThread::AsyncRequest const &);
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *> BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> BSTArray<BSTEventSink<SaveLoadMessageTypeEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *> BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> BSTArray<BSTEventSink<SaveLoadMessageTypeEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::end();
template hknpBodyId const * hkArrayBase<hknpBodyId>::end() const;
