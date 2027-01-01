#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nisteprotkey.h"
#include "gamebryo/corelibs/nianimation/nisteprotkey.local.h"

extern int NiStepRotKeyautoloaderresult;

NiStepRotKeyautoloader::NiStepRotKeyautoloader() {
    NiStepRotKeyautoloaderresult = NiStepRotKey::RegisterLoader();
}

void NiStepRotKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}
