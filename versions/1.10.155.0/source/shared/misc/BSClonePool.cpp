#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/misc/bsclonepool.h"

BSClonePools::~BSClonePools() {}

BSCloneReserver::BSCloneReserver(NiAVObject *apKey, unsigned int aiCloneCount) : spModel(apKey), iCloneCount(aiCloneCount) {
    if (spModel && aiCloneCount != 0)
        BSClonePools::QInstance().MakeClones(spModel, aiCloneCount);
}

BSCloneReserver::~BSCloneReserver() {
    if (spModel && iCloneCount != 0 && &BSClonePools::QInstance())
        BSClonePools::QInstance().KillClones(spModel, iCloneCount);
}
