#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/misc/bsclonepool.h"

BSClonePools::~BSClonePools() {}

void BSClonePools::Update() {
    AutoMemContext tempMemContext28(MC_GAME_PROJECTILE, true, __FILE__, __LINE__);
    BSAutoLock<BSNonReentrantSpinLock, BSAutoLockDefaultPolicy> poolsLock(Lock);

    Pools.ForEach([](unsigned __int64, const ClonePoolSmartPtr &aspPool) -> BSContainer::ForEachResult {
        unsigned int uicurrentClones = aspPool->AvailableClones.QSize() + aspPool->UsedClones.QSize();
        while (uicurrentClones < aspPool->uiDesiredClones) {
            NiCloningProcess process;
            process.SetScale(1.0f);
            aspPool->AvailableClones.Add(static_cast<NiAVObject *>(aspPool->spBaseObject->Clone(process)));
            ++uicurrentClones;
        }
        return BSContainer::Continue;
    });
}

BSCloneReserver::BSCloneReserver(NiAVObject *apKey, unsigned int aiCloneCount) : spModel(apKey), iCloneCount(aiCloneCount) {
    if (spModel && aiCloneCount != 0)
        BSClonePools::QInstance().MakeClones(spModel, aiCloneCount);
}

BSCloneReserver::~BSCloneReserver() {
    if (spModel && iCloneCount != 0 && &BSClonePools::QInstance())
        BSClonePools::QInstance().KillClones(spModel, iCloneCount);
}
