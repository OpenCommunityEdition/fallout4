#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bshavok/bhkcharrigidbodymanager.h"
#include "havok/source/common/base/thread/task/hktask.h"

class BSTArrayHeapAllocator;
class bhkCharRigidBodyController;
class bhkNPCollisionObject;
class hkStringBuf;
class hknpSolverData;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;

namespace `anonymous-namespace' {

class CharRigidBodyBetweenCollideAndSolveTask : public hkTask {
public:
    CharRigidBodyBetweenCollideAndSolveTask(bhkCharRigidBodyController *, hknpSolverData *, BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *, BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> *);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
private:
    bhkCharRigidBodyController * pCharRigidBodyController;  // 0x10
    hknpSolverData * pSolverData;  // 0x18
    BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> * pDeferredCommandsA;  // 0x20
    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> * pDeferredReleaseColObjs;  // 0x28
};

}  // namespace `anonymous-namespace'
