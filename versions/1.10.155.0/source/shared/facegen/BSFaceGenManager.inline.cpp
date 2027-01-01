// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSFaceGenDB { namespace TRI { class __declspec(dllexport) QueuedHandles; } }
class __declspec(dllexport) NiGeometryDataIteratorNiPoint3;
class __declspec(dllexport) TESRace;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) TESNPC;
class __declspec(dllexport) BGSHeadPart;
class __declspec(dllexport) BSFaceGenPendingHeadData;
class __declspec(dllexport) NiTexture;
class __declspec(dllexport) NiAVObject;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturearray.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nigeometrydataiterators.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitconvertingstrideiterator.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenmanager.local.h"
#include "shared/facegen/bsfacegenmodel.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/facegen/bsfacegenutils.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "shared/tesforms/character/bgscharactertintdef.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> &);
template bool BSResource::QBusy<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>(BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>> const &);
template BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::BSAutoQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *);
template BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::BSQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *, bool);
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::BSTArray();
template BSTArrayConstIterator<TESNPC *>::BSTArrayConstIterator(TESNPC *const *);
template BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::BSTCommonStaticMessageQueue();
template BSTMessageQueue<BSFaceGenManager::PendingCustomizationData>::BSTMessageQueue();
template BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::BSTObjectArena();
template BSTSingletonSDM<BSFaceGenManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry, 2>::BSTSmallArray();
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(BSFaceGenDB::TRI::QueuedHandles *);
template NiPointer<BSFaceGenModel>::NiPointer();
template NiPointer<BSFaceGenNiNode>::NiPointer();
template NiPointer<BSFaceGenPendingHeadData>::NiPointer(NiPointer<BSFaceGenPendingHeadData> const &);
template NiPointer<BSFaceGenPendingHeadData>::NiPointer();
template NiTConvertingStrideIterator<NiPoint3>::NiTConvertingStrideIterator(NiTConvertingStrideIterator<NiPoint3> const &);
template BSTLocklessQueue::ObjMultiProdCons<BSFaceGenManager::PendingCustomizationData, 128, 0>::ObjMultiProdCons();
template BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::PtrMultiProdCons();
template BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Page::Page(BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Page **&);
template BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::~BSAutoQueuedResourceCollection();
template BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::~BSQueuedResourceCollection();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::~BSTArray();
template BSTArrayConstIterator<TESNPC *>::~BSTArrayConstIterator();
template BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::~BSTCommonStaticMessageQueue();
template BSTMessageQueue<BSFaceGenManager::PendingCustomizationData>::~BSTMessageQueue();
template BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::~BSTObjectArena();
template BSTSingletonSDM<BSFaceGenManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSFaceGenManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry, 2>::~BSTSmallArray();
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template NiPointer<BSFaceGenModel>::~NiPointer();
template NiPointer<BSTextureArray::StaticTextureIndexed>::~NiPointer();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::~ObjQueueBase();
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSFaceGenUtils::FaceGenData *);
template BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, ::BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator=(BSFaceGenDB::TRI::QueuedHandles *);
template NiPointer<BSFaceGenModel> & NiPointer<BSFaceGenModel>::operator=(BSFaceGenModel *);
template NiPointer<BSFaceGenNiNode> & NiPointer<BSFaceGenNiNode>::operator=(BSFaceGenNiNode *);
template NiPointer<BSFaceGenPendingHeadData> & NiPointer<BSFaceGenPendingHeadData>::operator=(NiPointer<BSFaceGenPendingHeadData> const &);
template bool BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator!() const;
template bool BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSFaceGenUtils::FaceGenData const *) const;
template bool BSTArrayConstIterator<TESNPC *>::operator!=(BSTArrayConstIterator<TESNPC *> const &) const;
template struct EmitConversion<NiPointer<BSFaceGenModel>, BSFaceGenModel *>;
template struct EmitConversion<NiPointer<BSFaceGenPendingHeadData>, BSFaceGenPendingHeadData *>;
template BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, ::BSTSmartPointerGamebryoRefCount> const & BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::operator->();
template BSFaceGenDB::TRI::QueuedHandles * BSTSmartPointer<BSFaceGenDB::TRI::QueuedHandles, ::BSTSmartPointerGamebryoRefCount>::operator->() const;
template BSFaceGenNiNode * NiPointer<BSFaceGenNiNode>::operator->() const;
template BSTextureSet * NiPointer<BSTextureSet>::operator->() const;
template TESNPC *const & BSTArrayConstIterator<TESNPC *>::operator*() const;
template BSFaceGenUtils::FaceGenData & BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayConstIterator<TESNPC *> & BSTArrayConstIterator<TESNPC *>::operator++();
template BSFaceGenDB::TRI::QueuedHandles * BSTSmartPointerGamebryoRefCount<BSFaceGenDB::TRI::QueuedHandles>::Acquire(BSFaceGenDB::TRI::QueuedHandles *);
template BSFaceGenUtils::FaceGenData * BSTSmartPointerIntrusiveRefCount<BSFaceGenUtils::FaceGenData>::Acquire(BSFaceGenUtils::FaceGenData *);
template BSFaceGenModel * NiPointer<BSFaceGenModel>::Acquire(BSFaceGenModel *);
template unsigned int BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Add(BSFaceGenManager::PendingCustomizationData const &);
template void BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::Add(BSFaceGenManager::PendingCustomizationData *);
template BSFaceGenManager::PendingCustomizationData * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::AllocObject();
template void NiTConvertingStrideIterator<NiPoint3>::CheckArrayBounds_debug(__int64) const;
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::Clear(bool);
template void BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::Clear();
template void BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::ClearFront(bool);
template BSFaceGenManager::PendingCustomizationData * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::Consume();
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::DestructItems(unsigned int, unsigned int);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::DoClearHandles();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::DoForceLoad();
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::DoRegisterPostFlush();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::ForceLoad();
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::FreeObject(BSFaceGenManager::PendingCustomizationData *);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::GenerateKey();
template int BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::GetNumElements() const;
template int BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::GetNumQueuedElements() const;
template void NiTConvertingStrideIterator<NiPoint3>::Next();
template BSFaceGenManager::PendingCustomizationData * BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::Next();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::OnErrorImpl(BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, ::BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs>, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>> const &, BSFixedString const &, BSResource::ErrorCode);
template char const * BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::PageEnd(BSTObjectArena<BSFaceGenManager::PendingCustomizationData, BSTObjectArenaHeapAlloc, 128>::Page const *);
template bool BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::Pop(BSFaceGenManager::PendingCustomizationData &);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::Produce(BSFaceGenManager::PendingCustomizationData *);
template bool BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::Push(BSFaceGenManager::PendingCustomizationData const &);
template unsigned int BSTArray<TESNPC *, BSTArrayHeapAllocator>::QAllocSize() const;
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
template bool BSTArray<TESNPC *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>::Sync(BSIntToType<0>);
template bool BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::TryPop(BSFaceGenManager::PendingCustomizationData &);
template bool BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData, 128>::TryPush(BSFaceGenManager::PendingCustomizationData const &);
template BSTArrayConstIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<TESNPC *> BSTArray<TESNPC *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSHeadPart *> BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<TESNPC *> BSTArray<TESNPC *, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<TESNPC *, BSTArrayHeapAllocator>::AppendTo<TESNPC *, BSTArrayHeapAllocator>(BSTArray<TESNPC *, BSTArrayHeapAllocator> &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned short const &, BGSCharacterTint::BlendOp const &)>(void (&)(unsigned short const &, BGSCharacterTint::BlendOp const &), bool);
template BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>::BSTDefaultScatterTable();
template BSTHashMap<unsigned short, BGSCharacterTint::BlendOp, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, BGSCharacterTint::BlendOp, BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>>>::BSTHashMapBase();
template BSTScatterTable<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData, 256, 0>, BSFaceGenManager::PendingCustomizationData, 128, 0>::ObjQueueBase();
template BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned short, BGSCharacterTint::BlendOp, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, BGSCharacterTint::BlendOp, BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::DoGetBusyHandleCount();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned short const &, BGSCharacterTint::BlendOp const &);
template unsigned short const & BSTScatterTableDefaultKVStorage<unsigned short, BGSCharacterTint::BlendOp>::QKey() const;
template unsigned short const & BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BGSCharacterTint::BlendOp const & BSTScatterTableDefaultKVStorage<unsigned short, BGSCharacterTint::BlendOp>::QValue() const;
template BGSCharacterTint::BlendOp const & BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>::QValue() const;
#endif
