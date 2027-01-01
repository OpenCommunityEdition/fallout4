#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkcharproxycontroller.h"
#include "bshavok/bhkcharproxymanager.h"
#include "bshavok/bhkcharproxymanager.local.h"
#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/thread/task/hktask.h"

namespace {

CharProxyBeforeWholePhysicsUpdateTask::CharProxyBeforeWholePhysicsUpdateTask(bhkCharProxyController *apCharProxyController, BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *apDeferredCommandsA, BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs) : pCharProxyController(apCharProxyController), pDeferredCommandsA(apDeferredCommandsA), pDeferredReleaseColObjs(apDeferredReleaseColObjs) {}

CharProxyBeforeWholePhysicsUpdateTriggerSeenTask::CharProxyBeforeWholePhysicsUpdateTriggerSeenTask(bhkCharProxyController *apCharProxyController, BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *apDeferredCommandsA) : pCharProxyController(apCharProxyController), pDeferredCommandsA(apDeferredCommandsA) {}

}  // namespace
