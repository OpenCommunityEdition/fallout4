#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkcharproxycontroller.h"
#include "bshavok/bhkcharproxymanager.h"
#include "bshavok/bhkcharproxymanager.local.h"
#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/task/hktask.h"

bhkCharProxyManager::DeferredHkObjectInteractionsCmd::DeferredHkObjectInteractionsCmd(const bhkCharProxyManager::DeferredHkObjectInteractionsCmd &rhs) : pHkCharacterProxy(rhs.pHkCharacterProxy) {
    ObjectInteractionsA._append(hkContainerHeapAllocator::s_alloc, &rhs.ObjectInteractionsA[0], rhs.ObjectInteractionsA.getSize());
}

namespace {

CharProxyBeforeWholePhysicsUpdateTask::CharProxyBeforeWholePhysicsUpdateTask(bhkCharProxyController *apCharProxyController,
                                                                             BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,
                                                                             BSTAlignedHeapArrayAllocator<16>::Allocator> *apDeferredCommandsA, BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs) : pCharProxyController(apCharProxyController), pDeferredCommandsA(apDeferredCommandsA), pDeferredReleaseColObjs(apDeferredReleaseColObjs) {}

void CharProxyBeforeWholePhysicsUpdateTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Character Proxy BetweenCollideAndSolve";
}

CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::CharProxyBeforeWholePhysicsUpdateTriggerSeenTask(bhkCharProxyController *apCharProxyController, BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *apDeferredCommandsA) : pCharProxyController(apCharProxyController), pDeferredCommandsA(apDeferredCommandsA) {}

void CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Character Proxy BetweenCollideAndSolve ( Update Triggers Seen Only )";
}

}  // namespace

bhkCharProxyManager::~bhkCharProxyManager() {}
