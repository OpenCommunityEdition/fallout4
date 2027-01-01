#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nianimation/nistepposkey.h"
#include "gamebryo/corelibs/nianimation/nistepposkey.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern int NiStepPosKeyautoloaderresult;

NiStepPosKeyautoloader::NiStepPosKeyautoloader() {
    NiStepPosKeyautoloaderresult = NiStepPosKey::RegisterLoader();
}

float NiStepPosKey::ComputeMaxCurvature(NiAnimationKey *, unsigned int) {
    return 0.0f;
}

void NiStepPosKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiStepPosKey::Interpolate(float fTime, const NiAnimationKey *pkKey0, const NiAnimationKey *pkKey1, void *pvResult) {
    if (fTime < 1.0f)
        *static_cast<NiPoint3 *>(pvResult) = static_cast<const NiStepPosKey *>(pkKey0)->m_Pos;
    else
        *static_cast<NiPoint3 *>(pvResult) = static_cast<const NiStepPosKey *>(pkKey1)->m_Pos;
}
