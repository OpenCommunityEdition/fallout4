// The inline functions and templates of headers that the original's compiler wrote out for BSSystemMonitor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSCoreUtils { struct __declspec(dllexport) StackTrace; }
class __declspec(dllexport) BSSystemMonitorMessageModelInfoSendPacket;
class __declspec(dllexport) BSSystemMonitorMessageTextureInfoSendPacket;
class __declspec(dllexport) BSSystemMonitorMessageToggleCellInfo;
class __declspec(dllexport) BSSystemMonitorMessageToggleMemOps;
class __declspec(dllexport) BSSystemMonitorMessage;
class __declspec(dllexport) BSSystemMonitorMessageMemOps;

#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
#include "bssystemmonitor/bssystemmonitor.h"
#include "bssystemmonitor/bssystemmonitormessage.h"

template void BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSSysMonFrameCaptured> *const &>(unsigned int, unsigned int, BSTEventSink<BSSysMonFrameCaptured> *const &);
template unsigned int Find<BSTEventSink<BSSysMonFrameCaptured> *, ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured> *, BSTEventSink<BSSysMonFrameCaptured> *>, BSTArrayHeapAllocator, BSTEventSink<BSSysMonFrameCaptured> *>(BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSSysMonFrameCaptured> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured> *, BSTEventSink<BSSysMonFrameCaptured> *> const &);
template unsigned int Find<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator, BSTEventSink<BSSysMonFrameCaptured> *>(BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSSysMonFrameCaptured> *const &);
template bool IsInArray<BSTEventSink<BSSysMonFrameCaptured> *, ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured> *, BSTEventSink<BSSysMonFrameCaptured> *>, BSTArrayHeapAllocator, BSTEventSink<BSSysMonFrameCaptured> *>(BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSSysMonFrameCaptured> *const &, ArrayEqualFunctor<BSTEventSink<BSSysMonFrameCaptured> *, BSTEventSink<BSSysMonFrameCaptured> *> const &);
template bool IsInArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator, BSTEventSink<BSSysMonFrameCaptured> *>(BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSSysMonFrameCaptured> *const &);
template BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSSysMonFrameCaptured> *>::BSTArrayConstIterator(BSTEventSink<BSSysMonFrameCaptured> *const *);
template BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *>::BSTArrayIterator(BSTEventSink<BSSysMonFrameCaptured> **);
template BSTEventSource<BSSysMonFrameCaptured>::BSTEventSource<BSSysMonFrameCaptured>();
template BSTSingletonSDM<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>();
template BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>::BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>();
template BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0>();
template BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSSysMonFrameCaptured> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<BSSysMonFrameCaptured> *>::~BSTArrayConstIterator<BSTEventSink<BSSysMonFrameCaptured> *>();
template BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *>::~BSTArrayIterator<BSTEventSink<BSSysMonFrameCaptured> *>();
template BSTSingletonSDM<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>();
template BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>::~BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>();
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
