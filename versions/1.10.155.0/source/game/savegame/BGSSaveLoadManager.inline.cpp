// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstoptional.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsscript/bsscriptboundscript.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/uiblurmanager.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/tesforms/world/bgslocation.h"
#endif

#ifdef BETAVERSION
template unsigned int BSCRC32::CRC<BGSLocation *>(BGSLocation *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSLocation *>(BGSLocation *const &, unsigned int, BSIntToType<8>);
template void ClearArray<BGSSaveLoadFileEntry, BSTArrayHeapAllocator>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::ConstructItems<BGSSaveLoadFileEntry *const &>(unsigned int, unsigned int, BGSSaveLoadFileEntry *const &);
template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::ConstructItems<BSStringT<char, -1, DynamicMemoryManagementPol> const &>(unsigned int, unsigned int, BSStringT<char, -1, DynamicMemoryManagementPol> const &);
template unsigned int Find<BGSSaveLoadFileEntry *, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *>, BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> const &, BGSSaveLoadFileEntry *const &, unsigned int, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *> const &);
template unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry *, int (BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> const &, BGSSaveLoadFileEntry *const &, int (&)(BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *));
template unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry *, int (BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> const &, BGSSaveLoadFileEntry *const &, int (&)(BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), bool &);
template BSContainer::ForEachResult BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>>(BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry> &);
template bool RemoveFirstEqual<BGSSaveLoadFileEntry *, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *>, BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &, BGSSaveLoadFileEntry *const &, ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *> const &);
template bool RemoveFirstEqual<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator, BGSSaveLoadFileEntry *>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &, BGSSaveLoadFileEntry *const &);
template unsigned int SortedInsert<BGSSaveLoadFileEntry *, int (BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *), BSTArrayHeapAllocator>(BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> &, BGSSaveLoadFileEntry *const &, int (&)(BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *));
template BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>::ArrayElementDeleter<BGSSaveLoadFileEntry>();
template BSScrapArray<BSStringT<char, -1, DynamicMemoryManagementPol>>::BSScrapArray(unsigned int);
template BSScrapArray<BSScript::MergedBoundScript>::BSScrapArray<BSScript::MergedBoundScript>();
template BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>();
template BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::BSTArrayConstIterator(BSTEventSink<EndLoadGameEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::BSTArrayConstIterator(BSTEventSink<SaveLoadMessageTypeEvent> *const *);
template BSTArrayConstIterator<BGSSaveLoadFileEntry *>::BSTArrayConstIterator(BGSSaveLoadFileEntry *const *);
template BSTArrayConstIterator<BGSSaveLoadFileEntry *>::BSTArrayConstIterator(BSTArrayConstIterator<BGSSaveLoadFileEntry *> const &);
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::BSTArrayIterator(BSTEventSink<EndLoadGameEvent> **);
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::BSTArrayIterator(BSTEventSink<SaveLoadMessageTypeEvent> **);
template BSTArrayIterator<BGSSaveLoadFileEntry *>::BSTArrayIterator(BGSSaveLoadFileEntry **);
template BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>();
template BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>::BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>();
template BSTOptional<SaveLoadMessageType>::BSTOptional(SaveLoadMessageType const &);
template BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::BSTSetKeyValuePolicy(BGSLocation *const &, BGSLocation *const &);
template BSTValueEvent<SaveLoadMessageType>::BSTValueEvent(SaveLoadMessageType const &);
template BSTLocklessQueue::ObjMultiProdCons<BGSSaveLoadThread::AsyncRequest, 8, 0>::ObjMultiProdCons<BGSSaveLoadThread::AsyncRequest, 8, 0>();
template BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>();
template hkEnum<hkCommand::PrimaryType, unsigned char>::hkEnum<hkCommand::PrimaryType, unsigned char>();
template BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::~BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>();
template BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::~BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::~BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>();
template BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::~BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>();
template BSTArrayConstIterator<BGSSaveLoadFileEntry *>::~BSTArrayConstIterator<BGSSaveLoadFileEntry *>();
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::~BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::~BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>();
template BSTArrayIterator<BGSSaveLoadFileEntry *>::~BSTArrayIterator<BGSSaveLoadFileEntry *>();
template BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>::~BSTCommonStaticMessageQueue<BGSSaveLoadThread::AsyncRequest, 8>();
template BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>::~BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>();
template BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::~BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>();
template BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>();
template BSTValueEvent<SaveLoadMessageType>::~BSTValueEvent<SaveLoadMessageType>();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>();
template void hkEnum<hkCommand::PrimaryType, unsigned char>::operator=(hkCommand::PrimaryType);
template bool BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> const &) const;
template bool BSTArrayConstIterator<BGSSaveLoadFileEntry *>::operator!=(BSTArrayConstIterator<BGSSaveLoadFileEntry *> const &) const;
template BGSSaveLoadFileEntry *const & BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSSaveLoadFileEntry *const & BSTArrayConstIterator<BGSSaveLoadFileEntry *>::operator*() const;
template BSTEventSink<EndLoadGameEvent> *& BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::operator*() const;
template BSTEventSink<SaveLoadMessageTypeEvent> *& BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator*() const;
template BGSSaveLoadFileEntry *& BSTArrayIterator<BGSSaveLoadFileEntry *>::operator*() const;
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *> & BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> & BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator++();
template BSTArrayIterator<BGSSaveLoadFileEntry *> & BSTArrayIterator<BGSSaveLoadFileEntry *>::operator++();
template BSTArrayConstIterator<BGSSaveLoadFileEntry *> & BSTArrayConstIterator<BGSSaveLoadFileEntry *>::operator--();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSSaveLoadFileEntry>::operator()(BGSSaveLoadFileEntry *);
template bool ArrayEqualFunctor<BGSSaveLoadFileEntry *, BGSSaveLoadFileEntry *>::operator()(BGSSaveLoadFileEntry *const &, BGSSaveLoadFileEntry *const &) const;
template BGSSaveLoadThread::AsyncRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::AllocObject();
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Clear();
template BGSSaveLoadThread::AsyncRequest * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::Consume();
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::FreeObject(BGSSaveLoadThread::AsyncRequest *);
template BGSSaveLoadFileEntry *& BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::GetLast();
template BSStringT<char, -1, DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::GetLast();
template bool BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSSaveLoadFileEntry *const &);
template bool BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Insert(unsigned int, BSStringT<char, -1, DynamicMemoryManagementPol> const &);
template bool BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BGSSaveLoadThread::AsyncRequest * BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>::Next();
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSSaveLoadThread::AsyncRequest, 16, 0>, BGSSaveLoadThread::AsyncRequest, 8, 0>::Produce(BGSSaveLoadThread::AsyncRequest *);
template UIBlurManager *& BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::QInstancePtr();
template BGSLocation *const & BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::QKey() const;
template BGSLocation *const & BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::QValue() const;
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<BGSSaveLoadFileEntry *> BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator>::REnd();
template void BSTSmartPointerIntrusiveRefCount<BSScript::BoundScript>::Release(BSScript::BoundScript *);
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
#endif
