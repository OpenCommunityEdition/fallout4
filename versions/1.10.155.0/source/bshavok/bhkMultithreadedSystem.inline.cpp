// The inline functions and templates of headers that the original's compiler wrote out for bhkMultithreadedSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkThreadPool;
class __declspec(dllexport) hkJobQueue;

#include <new>
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkmultithreadedsystem.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/thread/pool/hkthreadpool.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"

template BSTSingletonSDM<bhkMultithreadedSystem, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem, BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>::BSTSingletonSDMOpStaticBuffer();
template BSTTuple<hkTaskQueue *, hkTaskQueue::WaitingMode>::BSTTuple();
template BSTSingletonSDM<bhkMultithreadedSystem, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkMultithreadedSystem, BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkMultithreadedSystem>::~BSTSingletonSDMOpStaticBuffer();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkJobQueueCinfo(); }
#pragma inline_depth()
