// The inline functions and templates of headers that the original's compiler wrote out for MemoryTraceWriteThread.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace StackTrace { class __declspec(dllexport) Win32WritePolicy; }
#endif

#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstsingleton.h"
#include "bscore/imemorymanagerfile.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bssystem/bstmessagequeue.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
// template BSTCommonStaticMessageQueue<StackTrace::StackFrameDatum, 256>::BSTCommonStaticMessageQueue();
#ifndef BETAVERSION
template BSTMessageQueue<StackTrace::StackFrameDatum>::BSTMessageQueue();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<StackTrace::MemoryTraceWrite, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTraceWrite, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>>>::BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>::BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template BSTLocklessQueue::ObjMultiProdCons<StackTrace::StackFrameDatum, 256, 0>::ObjMultiProdCons();
#endif
#ifndef BETAVERSION
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>, StackTrace::StackFrameDatum, 256, 0>::ObjQueueBase();
#endif
#ifndef BETAVERSION
template BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>::PtrMultiProdCons();
#endif
#ifndef BETAVERSION
template BSTCommonStaticMessageQueue<StackTrace::StackFrameDatum, 256>::~BSTCommonStaticMessageQueue();
#endif
#ifndef BETAVERSION
template BSTMessageQueue<StackTrace::StackFrameDatum>::~BSTMessageQueue();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<StackTrace::MemoryTraceWrite, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<StackTrace::MemoryTraceWrite, BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>>>::~BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<StackTrace::MemoryTraceWrite>::~BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template void BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>::Add(StackTrace::StackFrameDatum *);
#endif
#ifndef BETAVERSION
template StackTrace::StackFrameDatum * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>, StackTrace::StackFrameDatum, 256, 0>::AllocObject();
#endif
template struct Emit<unsigned int (*)(unsigned int, char *), &BSGetCurrentDirectory>;
#ifndef BETAVERSION
template void BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>::Clear();
#endif
#ifndef BETAVERSION
template StackTrace::StackFrameDatum * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>, StackTrace::StackFrameDatum, 256, 0>::Consume();
#endif
#ifndef BETAVERSION
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>, StackTrace::StackFrameDatum, 256, 0>::FreeObject(StackTrace::StackFrameDatum *);
#endif
#ifndef BETAVERSION
template StackTrace::StackFrameDatum * BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>::Next();
#endif
#ifndef BETAVERSION
template bool BSTCommonStaticMessageQueue<StackTrace::StackFrameDatum, 256>::Pop(StackTrace::StackFrameDatum &);
#endif
#ifndef BETAVERSION
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>, StackTrace::StackFrameDatum, 256, 0>::Produce(StackTrace::StackFrameDatum *);
#endif
#ifndef BETAVERSION
template bool BSTCommonStaticMessageQueue<StackTrace::StackFrameDatum, 256>::Push(StackTrace::StackFrameDatum const &);
#endif
template IMemoryManagerFileFactory & BSTSingletonExplicit<IMemoryManagerFileFactory>::QInstance();
#ifndef BETAVERSION
template void BSTLocklessQueue::PtrMultiProdCons<StackTrace::StackFrameDatum, 512, 0>::Sync(BSIntToType<0>);
#endif
#ifndef BETAVERSION
template bool BSTCommonStaticMessageQueue<StackTrace::StackFrameDatum, 256>::TryPop(StackTrace::StackFrameDatum &);
#endif
#ifndef BETAVERSION
template bool BSTCommonStaticMessageQueue<StackTrace::StackFrameDatum, 256>::TryPush(StackTrace::StackFrameDatum const &);
#endif
#endif
