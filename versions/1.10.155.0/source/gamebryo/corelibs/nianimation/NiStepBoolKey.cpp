#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nistepboolkey.h"
#include "gamebryo/corelibs/nianimation/nistepboolkey.local.h"

extern int NiStepBoolKeyautoloaderresult;

NiStepBoolKeyautoloader::NiStepBoolKeyautoloader() {
    NiStepBoolKeyautoloaderresult = NiStepBoolKey::RegisterLoader();
}

void NiStepBoolKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    SetInterpFunction(eContent, eType, Interpolate);
    SetCurvatureFunction(eContent, eType, 0);
    SetEqualFunction(eContent, eType, Equal);
    SetInterpD1Function(eContent, eType, 0);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInterpD2Function(eContent, eType, 0);
    SetInsertFunction(eContent, eType, Insert);
}
