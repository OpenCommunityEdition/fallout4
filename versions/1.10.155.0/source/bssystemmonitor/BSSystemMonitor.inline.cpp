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

#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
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
#include "bscore/bstobjectarena.h"
#endif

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
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(AddressSpaceInfo *, BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::~BSTArray();
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template bool BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template AddressSpaceInfo::PAGE_STATE & BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::operator[](unsigned int);
template AddressSpaceInfo & BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<AddressSpaceInfo::PAGE_STATE, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::End() const;
template char const * BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page const *);
template AddressSpaceInfo const * BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template void BSTObjectArena<AddressSpaceInfo, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
#endif
