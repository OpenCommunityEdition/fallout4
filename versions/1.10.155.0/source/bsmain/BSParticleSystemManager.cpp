#include "bscore/bsreadwritelock.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/globalfunc.local.h"

namespace { extern BSReadWriteLock ParticleSystemManagerLock; }

void BSParticleSystemManager::ReadLock() {
    ParticleSystemManagerLock.LockForRead();
}

void BSParticleSystemManager::ReadUnlock() {
    ParticleSystemManagerLock.UnlockRead();
}

namespace {

CullChildMarkersFunctor::CullChildMarkersFunctor(bool abCull) : bCull(abCull) {}

}  // namespace

void BSParticleSystemManager::CopyMembers(BSParticleSystemManager *pDest, NiCloningProcess &arCloneData) {
    NiNode::CopyMembers(pDest, arCloneData);
}
