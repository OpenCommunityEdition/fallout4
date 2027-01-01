#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bshavok/bhkcharproxymanager.h"
#include "havok/source/common/base/thread/task/hktask.h"

class BSTArrayHeapAllocator;
class bhkCharProxyController;
class bhkNPCollisionObject;
class hkStringBuf;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;

namespace `anonymous-namespace' {

class CharProxyBeforeWholePhysicsUpdateTask : public hkTask {
public:
    CharProxyBeforeWholePhysicsUpdateTask(bhkCharProxyController *, BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *, BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> *);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
private:
    bhkCharProxyController * pCharProxyController;  // 0x10
    BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> * pDeferredCommandsA;  // 0x18
    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> * pDeferredReleaseColObjs;  // 0x20
};

class CharProxyBeforeWholePhysicsUpdateTriggerSeenTask : public hkTask {
public:
    CharProxyBeforeWholePhysicsUpdateTriggerSeenTask(bhkCharProxyController *, BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
private:
    bhkCharProxyController * pCharProxyController;  // 0x10
    BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> * pDeferredCommandsA;  // 0x18
};

}  // namespace `anonymous-namespace'
