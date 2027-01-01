#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffectparticle.local.h"

const NiPointer<NiAVObject> &BGSParticleObjectCloneTask::QClone() const {
    return spClone;
}

bool BGSParticleObjectCloneTask::QAddedToBackgroundProcess() const {
    return uiAdded != 0;
}
