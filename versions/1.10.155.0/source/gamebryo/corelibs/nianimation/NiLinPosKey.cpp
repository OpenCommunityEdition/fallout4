#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilinposkey.h"
#include "gamebryo/corelibs/nianimation/nilinposkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiLinPosKeyautoloaderresult;
extern bool bRegistered;

NiLinPosKeyautoloader::NiLinPosKeyautoloader() {
    NiLinPosKeyautoloaderresult = NiLinPosKey::RegisterLoader();
}

int NiLinPosKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_keysizes[7] = 16;
    ms_loaders[7] = CreateFromStream;
    ms_saves[7] = SaveToStream;
    ms_copies[7] = Copy;
    ms_arrays[7] = CreateArray;
    ms_deletes[7] = DeleteArray;
    ms_curves[7] = ComputeMaxCurvature;
    ms_interps[7] = Interpolate;
    ms_interpd1s[7] = InterpolateD1;
    ms_interpd2s[7] = InterpolateD2;
    ms_equals[7] = Equal;
    ms_fillderived[7] = FillDerivedVals;
    ms_inserts[7] = Insert;
    return 1;
}

float NiLinPosKey::ComputeMaxCurvature(NiAnimationKey *, unsigned int) {
    return 0.0f;
}

void NiLinPosKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}
