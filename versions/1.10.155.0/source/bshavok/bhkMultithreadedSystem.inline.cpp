// The inline functions and templates of headers that the original's compiler wrote out for bhkMultithreadedSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkJobQueue;
class __declspec(dllexport) hkThreadPool;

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
