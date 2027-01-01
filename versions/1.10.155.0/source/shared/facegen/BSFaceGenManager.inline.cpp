// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bstexturearray.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsshadertextureset.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenmodel.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/facegen/bsfacegenutils.h"
#include "shared/tesforms/character/bgsheadpart.h"
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#endif

template bool BSResource::QBusy<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>(BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>> const &);
template BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>();
template BSTMessageQueue<BSFaceGenManager::PendingCustomizationData>::BSTMessageQueue<BSFaceGenManager::PendingCustomizationData>();
template BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>();
template BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>>>::BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>::BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>();
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(BSFaceGenDB::TRI::QueuedHandles *);
template NiPointer<BSFaceGenModel>::NiPointer<BSFaceGenModel>();
template NiPointer<BSFaceGenNiNode>::NiPointer<BSFaceGenNiNode>();
template NiPointer<BSFaceGenPendingHeadData>::NiPointer(NiPointer<BSFaceGenPendingHeadData> const &);
template NiPointer<BSFaceGenPendingHeadData>::NiPointer<BSFaceGenPendingHeadData>();
template BSTLocklessQueue::ObjMultiProdCons<BSFaceGenManager::PendingCustomizationData, 128, 0>::ObjMultiProdCons<BSFaceGenManager::PendingCustomizationData, 128, 0>();
template BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>();
template BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Page::Page(BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Page **&);
template BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::~BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>();
template BSTMessageQueue<BSFaceGenManager::PendingCustomizationData>::~BSTMessageQueue<BSFaceGenManager::PendingCustomizationData>();
template BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::~BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>();
template BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>::~BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>();
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, BSTSmartPointerGamebryoRefCount>();
template NiPointer<BSFaceGenModel>::~NiPointer<BSFaceGenModel>();
template NiPointer<BSTextureArray::StaticTextureIndexed>::~NiPointer<BSTextureArray::StaticTextureIndexed>();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::~ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>();
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>::operator=(BSFaceGenUtils::FaceGenData *);
template BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, BSTSmartPointerGamebryoRefCount>::operator=(BSFaceGenDB::TRI::QueuedHandles *);
template NiPointer<BSFaceGenModel> & NiPointer<BSFaceGenModel>::operator=(BSFaceGenModel *);
template NiPointer<BSFaceGenNiNode> & NiPointer<BSFaceGenNiNode>::operator=(BSFaceGenNiNode *);
template NiPointer<BSFaceGenPendingHeadData> & NiPointer<BSFaceGenPendingHeadData>::operator=(NiPointer<BSFaceGenPendingHeadData> const &);
template bool BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, BSTSmartPointerGamebryoRefCount>::operator!() const;
template bool BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>::operator==(BSFaceGenUtils::FaceGenData const *) const;
template BSFaceGenDB::TRI::QueuedHandles * BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, BSTSmartPointerGamebryoRefCount>::operator->() const;
template BSFaceGenNiNode * NiPointer<BSFaceGenNiNode>::operator->() const;
template BSTextureSet * NiPointer<BSTextureSet>::operator->() const;
template BSFaceGenUtils::FaceGenData & BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSFaceGenDB::TRI::QueuedHandles * BSTSmartPointerGamebryoRefCount<BSFaceGenDB::TRI::QueuedHandles>::Acquire(BSFaceGenDB::TRI::QueuedHandles *);
template BSFaceGenUtils::FaceGenData * BSTSmartPointerIntrusiveRefCount<BSFaceGenUtils::FaceGenData>::Acquire(BSFaceGenUtils::FaceGenData *);
template BSFaceGenModel * NiPointer<BSFaceGenModel>::Acquire(BSFaceGenModel *);
template unsigned int BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Add(BSFaceGenManager::PendingCustomizationData const &);
template void BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::Add(BSFaceGenManager::PendingCustomizationData *);
template BSFaceGenManager::PendingCustomizationData * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::AllocObject();
template void BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::Clear();
template void BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::ClearFront(bool);
template BSFaceGenManager::PendingCustomizationData * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::Consume();
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::FreeObject(BSFaceGenManager::PendingCustomizationData *);
template int BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::GetNumElements() const;
template int BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::GetNumQueuedElements() const;
template BSFaceGenManager::PendingCustomizationData * BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::Next();
template char const * BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::PageEnd(BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Page const *);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::Produce(BSFaceGenManager::PendingCustomizationData *);
template unsigned int BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::QCount() const;
template bool BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::QEmpty() const;
template BSFaceGenManager::PendingCustomizationData & BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::QFront();
template unsigned int BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::QSize() const;
template void BSTSmartPointerGamebryoRefCount<BSFaceGenDB::TRI::QueuedHandles>::Release(BSFaceGenDB::TRI::QueuedHandles *);
template void BSTSmartPointerIntrusiveRefCount<BSFaceGenUtils::FaceGenData>::Release(BSFaceGenUtils::FaceGenData *);
template void NiPointer<BSFaceGenModel>::Release(BSFaceGenModel *);
template void NiPointer<BSTextureArray::StaticTextureIndexed>::Release(BSTextureArray::StaticTextureIndexed *);
template void BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Reserve();
template void BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::Sync(BSIntToType<0>);
template bool BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::TryPop(BSFaceGenManager::PendingCustomizationData &);
template bool BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::TryPush(BSFaceGenManager::PendingCustomizationData const &);
template BSTArrayConstIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::end() const;

#ifdef BETAVERSION
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>();
template BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>::~BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>();
template BSTHashMap<unsigned short, BGSCharacterTint::BlendOp, BSTDefaultScatterTable>::~BSTHashMap<unsigned short, BGSCharacterTint::BlendOp, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, BGSCharacterTint::BlendOp, BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned short, BGSCharacterTint::BlendOp, BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>>>();
template BSTScatterTable<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>, 8>>();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned short const &, BGSCharacterTint::BlendOp const &);
template unsigned short const & BSTScatterTableDefaultKVStorage<unsigned short, BGSCharacterTint::BlendOp>::QKey() const;
template unsigned short const & BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BGSCharacterTint::BlendOp const & BSTScatterTableDefaultKVStorage<unsigned short, BGSCharacterTint::BlendOp>::QValue() const;
template BGSCharacterTint::BlendOp const & BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, BSTScatterTableDefaultKVStorage>::QValue() const;
#endif
