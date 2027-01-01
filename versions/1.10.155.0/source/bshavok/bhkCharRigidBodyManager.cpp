#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkcharrigidbodycontroller.h"
#include "bshavok/bhkcharrigidbodymanager.h"
#include "bshavok/bhkcharrigidbodymanager.local.h"
#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/common/base/thread/task/hktask.h"

namespace {

CharRigidBodyBetweenCollideAndSolveTask::CharRigidBodyBetweenCollideAndSolveTask(bhkCharRigidBodyController *apCharRigidBodyController,
                                                                                 hknpSolverData *apSolverData,
                                                                                 BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator> *apDeferredCommandsA, BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> *apDeferredReleaseColObjs) : pCharRigidBodyController(apCharRigidBodyController), pSolverData(apSolverData), pDeferredCommandsA(apDeferredCommandsA), pDeferredReleaseColObjs(apDeferredReleaseColObjs) {}

void CharRigidBodyBetweenCollideAndSolveTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Character Rigid Body BetweenCollideAndSolve";
}

}  // namespace

bhkCharRigidBodyManager::~bhkCharRigidBodyManager() {}
