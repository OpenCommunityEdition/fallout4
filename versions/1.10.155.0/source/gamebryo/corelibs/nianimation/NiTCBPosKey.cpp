#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nitcbposkey.h"
#include "gamebryo/corelibs/nianimation/nitcbposkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiTCBPosKeyautoloaderresult;
extern bool bRegistered;

NiTCBPosKeyautoloader::NiTCBPosKeyautoloader() {
    NiTCBPosKeyautoloaderresult = NiTCBPosKey::RegisterLoader();
}

int NiTCBPosKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_keysizes[9] = 76;
    ms_loaders[9] = CreateFromStream;
    ms_saves[9] = SaveToStream;
    ms_copies[9] = Copy;
    ms_arrays[9] = CreateArray;
    ms_deletes[9] = DeleteArray;
    ms_curves[9] = ComputeMaxCurvature;
    ms_interps[9] = Interpolate;
    ms_interpd1s[9] = InterpolateD1;
    ms_interpd2s[9] = InterpolateD2;
    ms_equals[9] = Equal;
    ms_fillderived[9] = FillDerivedVals;
    ms_inserts[9] = Insert;
    return 1;
}

void NiTCBPosKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    *static_cast<NiTCBPosKey *>(pkNewKey) = *static_cast<const NiTCBPosKey *>(pkOrigKey);
}
