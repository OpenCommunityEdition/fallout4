#include "bscore/bsreadwritelock.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/misc/globalfunc.local.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#endif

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

#ifdef BETAVERSION
void BSParticleSystemManager::GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings) {
    NiNode::GetViewerStrings(pkStrings);
}
#endif
