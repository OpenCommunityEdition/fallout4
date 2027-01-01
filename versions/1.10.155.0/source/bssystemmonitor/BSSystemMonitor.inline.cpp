// The inline functions and templates of headers that the original's compiler wrote out for BSSystemMonitor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSSysMonFrameCaptured;
class __declspec(dllexport) BSSystemMonitorMessage;
class __declspec(dllexport) BSSystemMonitorMessageMemOps;
class __declspec(dllexport) BSSystemMonitorMessageMemoryCaptureEnd;
class __declspec(dllexport) BSSystemMonitorMessageModelInfoSendBegin;
class __declspec(dllexport) BSSystemMonitorMessageModelInfoSendEnd;
class __declspec(dllexport) BSSystemMonitorMessageScreenshotSize;
class __declspec(dllexport) BSSystemMonitorMessageTextureInfoSendBegin;
class __declspec(dllexport) BSSystemMonitorMessageTextureInfoSendEnd;
namespace BSCoreUtils { struct __declspec(dllexport) StackTrace; }
class __declspec(dllexport) BSSystemMonitorMessageModelInfoSendPacket;
class __declspec(dllexport) BSSystemMonitorMessageTextureInfoSendPacket;
class __declspec(dllexport) NiTexture;
class __declspec(dllexport) BSSystemMonitorMessageToggleCellInfo;
class __declspec(dllexport) BSSystemMonitorMessageToggleMemOps;
#ifdef BETAVERSION
class __declspec(dllexport) BSSystemMonitorMessageMemoryCaptureBegin;
class __declspec(dllexport) PlatformVirtualAllocLog;
#endif

#include <new>
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystemmonitor/bssystemmonitor.h"
#include "bssystemmonitor/bssystemmonitor.local.h"
#include "bssystemmonitor/bssystemmonitormessage.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#ifdef BETAVERSION
#include "bscore/bscorememory.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bststatichashmap.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>>::CachedForEach<SendModelInfoFunctor>(SendModelInfoFunctor &);
template void BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSSysMonFrameCaptured> *const &>(unsigned int, unsigned int, BSTEventSink<BSSysMonFrameCaptured> *const &);
template unsigned int Find<BSTEventSink<BSSysMonFrameCaptured> *, ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured> *, BSTEventSink<BSSysMonFrameCaptured> *>, BSTArrayHeapAllocator, BSTEventSink<BSSysMonFrameCaptured> *>(BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSSysMonFrameCaptured> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured> *, BSTEventSink<BSSysMonFrameCaptured> *> const &);
template unsigned int Find<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator, BSTEventSink<BSSysMonFrameCaptured> *>(BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSSysMonFrameCaptured> *const &);
template bool IsInArray<BSTEventSink<BSSysMonFrameCaptured> *, ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured> *, BSTEventSink<BSSysMonFrameCaptured> *>, BSTArrayHeapAllocator, BSTEventSink<BSSysMonFrameCaptured> *>(BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSSysMonFrameCaptured> *const &, ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured> *, BSTEventSink<BSSysMonFrameCaptured> *> const &);
template bool IsInArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator, BSTEventSink<BSSysMonFrameCaptured> *>(BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSSysMonFrameCaptured> *const &);
template BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSSysMonFrameCaptured> *>::BSTArrayConstIterator(BSTEventSink<BSSysMonFrameCaptured> *const *);
template BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *>::BSTArrayIterator(BSTEventSink<BSSysMonFrameCaptured> **);
template BSTEventSource<BSSysMonFrameCaptured>::BSTEventSource();
template BSTSingletonSDM<BSSystemMonitor, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>::BSTSingletonSDMOpStaticBuffer();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::ObjQueueBase();
template BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>::PtrMultiProdCons();
template BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSSysMonFrameCaptured> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *>::~BSTArrayIterator();
template BSTSingletonSDM<BSSystemMonitor, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>::~BSTSingletonSDMOpStaticBuffer();
template bool BSTArrayConstIterator<BSTEventSink<BSSysMonFrameCaptured> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSSysMonFrameCaptured> *> const &) const;
template BSTEventSink<BSSysMonFrameCaptured> *const & BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BSSysMonFrameCaptured> *& BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *> & BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured> *, BSTEventSink<BSSysMonFrameCaptured> *>::operator()(BSTEventSink<BSSysMonFrameCaptured> *const &, BSTEventSink<BSSysMonFrameCaptured> *const &) const;
template unsigned int BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSSysMonFrameCaptured> *const &);
template void BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>::Add(BSSystemMonitorMessageMemOps::MemOp *);
template unsigned int BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSSystemMonitorMessageMemOps::MemOp * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::AllocObject();
template struct Emit<void (*)(BSCoreUtils::StackTrace &, unsigned int, bool), &BSCaptureStackBackTrace>;
template void BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>::Clear();
template BSSystemMonitorMessageMemOps::MemOp * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::Consume();
template void BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::FreeObject(BSSystemMonitorMessageMemOps::MemOp *);
template int BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>::GetNumElements() const;
template int BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::GetNumQueuedElements() const;
template void BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSSystemMonitorMessageMemOps::MemOp * BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>::Next();
template void BSTEventSource<BSSysMonFrameCaptured>::Notify(BSSysMonFrameCaptured const &);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>, BSSystemMonitorMessageMemOps::MemOp, 1024, 0>::Produce(BSSystemMonitorMessageMemOps::MemOp *);
template BSSystemMonitor *& BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::QInstancePtr();
template void BSTEventSource<BSSysMonFrameCaptured>::RegisterSink(BSTEventSink<BSSysMonFrameCaptured> *);
template void BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>::Sync(BSIntToType<0>);
template void BSTEventSource<BSSysMonFrameCaptured>::UnregisterSink(BSTEventSink<BSSysMonFrameCaptured> *);
template BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *> BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *> BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BSScrapArray<AddressSpaceInfo::PAGE_STATE>::BSScrapArray();
template BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::BSTArray();
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConstIterator::ConstIterator(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(AddressSpaceInfo *, BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Iterator::Iterator(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::~BSTArray();
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Iterator::~Iterator();
template bool BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConstIterator const &) const;
template bool BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template AddressSpaceInfo::PAGE_STATE & BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::operator[](unsigned int);
template AddressSpaceInfo & BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Iterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Iterator BSTHashMapBase<BSTHashMapTraits<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>>>::Begin();
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::BeginImpl();
template void BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Iterator BSTHashMapBase<BSTHashMapTraits<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>>>::End();
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::EndImpl();
template void BSTHashMapBase<BSTHashMapTraits<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>>>::GetKey(BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConstIterator const &, void const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::GetKeyImpl(BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConstIterator const &, void const *&) const;
template BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::GetOccupied(BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage> const *);
template void BSTHashMapBase<BSTHashMapTraits<void const *, PlatformVirtualAllocLog, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<void const *, PlatformVirtualAllocLog>>>::GetValue(BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConstIterator const &, PlatformVirtualAllocLog &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::GetValueImpl(BSTScatterTableBase<BSTScatterTableTraits<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTStaticHashMapBase<void const *, PlatformVirtualAllocLog, 4096, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<void const *, PlatformVirtualAllocLog, ::BSTScatterTableDefaultKVStorage>>, 4096>>::ConstIterator const &, PlatformVirtualAllocLog &) const;
template char const * BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page const *);
template AddressSpaceInfo const * BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template void BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSSystemMonitorMessageMemOps::MemOp(); }
void EmitCall2(void *p) { ::new (p) BSSystemMonitorMessageModelInfoSendPacket::ModelInfo(); }
void EmitCall3(void *p) { ::new (p) BSSystemMonitorMessageTextureInfoSendPacket::TextureInfo(); }
#pragma inline_depth()
