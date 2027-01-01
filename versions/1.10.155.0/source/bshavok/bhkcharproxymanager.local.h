#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bshavok/bhkcharproxymanager.h"
#include "havok/common/base/thread/task/hktask.h"

class BSTArrayHeapAllocator;
class bhkCharProxyController;
class bhkNPCollisionObject;
class hkStringBuf;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;

namespace {

class CharProxyBeforeWholePhysicsUpdateTask : public hkTask {
public:
    CharProxyBeforeWholePhysicsUpdateTask(bhkCharProxyController *, BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *, BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> *);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
private:
    bhkCharProxyController *pCharProxyController;
    BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *pDeferredCommandsA;
    BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> *pDeferredReleaseColObjs;
};

class CharProxyBeforeWholePhysicsUpdateTriggerSeenTask : public hkTask {
public:
    CharProxyBeforeWholePhysicsUpdateTriggerSeenTask(bhkCharProxyController *, BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
private:
    bhkCharProxyController *pCharProxyController;
    BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *pDeferredCommandsA;
};

}  // namespace
