#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilinfloatkey.h"
#include "gamebryo/corelibs/nianimation/nilinfloatkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiLinFloatKeyautoloaderresult;
extern bool bRegistered;

NiLinFloatKeyautoloader::NiLinFloatKeyautoloader() {
    NiLinFloatKeyautoloaderresult = NiLinFloatKey::RegisterLoader();
}

int NiLinFloatKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[1] = CreateFromStream;
    ms_keysizes[1] = 8;
    ms_saves[1] = SaveToStream;
    ms_curves[1] = 0;
    ms_copies[1] = Copy;
    ms_interpd1s[1] = 0;
    ms_arrays[1] = CreateArray;
    ms_interpd2s[1] = 0;
    ms_deletes[1] = DeleteArray;
    ms_interps[1] = Interpolate;
    ms_equals[1] = Equal;
    ms_fillderived[1] = FillDerivedVals;
    ms_inserts[1] = Insert;
    return 1;
}

void NiLinFloatKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    SetInterpFunction(eContent, eType, Interpolate);
    SetCurvatureFunction(eContent, eType, 0);
    SetEqualFunction(eContent, eType, Equal);
    SetInterpD1Function(eContent, eType, 0);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInterpD2Function(eContent, eType, 0);
    SetInsertFunction(eContent, eType, Insert);
}

void NiLinFloatKey::FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char) {
}
