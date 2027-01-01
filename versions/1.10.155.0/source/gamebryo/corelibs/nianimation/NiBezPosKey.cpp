#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibezposkey.h"
#include "gamebryo/corelibs/nianimation/nibezposkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiBezPosKeyautoloaderresult;
extern bool bRegistered;

NiBezPosKeyautoloader::NiBezPosKeyautoloader() {
    NiBezPosKeyautoloaderresult = NiBezPosKey::RegisterLoader();
}

int NiBezPosKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_keysizes[8] = 64;
    ms_loaders[8] = CreateFromStream;
    ms_saves[8] = SaveToStream;
    ms_copies[8] = Copy;
    ms_arrays[8] = CreateArray;
    ms_deletes[8] = DeleteArray;
    ms_curves[8] = ComputeMaxCurvature;
    ms_interps[8] = Interpolate;
    ms_interpd1s[8] = InterpolateD1;
    ms_interpd2s[8] = InterpolateD2;
    ms_equals[8] = Equal;
    ms_fillderived[8] = FillDerivedVals;
    ms_inserts[8] = Insert;
    return 1;
}

void NiBezPosKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    *static_cast<NiBezPosKey *>(pkNewKey) = *static_cast<const NiBezPosKey *>(pkOrigKey);
}
