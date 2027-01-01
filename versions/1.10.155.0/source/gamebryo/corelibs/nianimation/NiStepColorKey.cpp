#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nistepcolorkey.h"
#include "gamebryo/corelibs/nianimation/nistepcolorkey.local.h"

extern int NiStepColorKeyautoloaderresult;

NiStepColorKeyautoloader::NiStepColorKeyautoloader() {
    NiStepColorKeyautoloaderresult = NiStepColorKey::RegisterLoader();
}

void NiStepColorKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}
