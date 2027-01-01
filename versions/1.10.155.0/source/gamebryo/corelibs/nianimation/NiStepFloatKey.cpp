#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nistepfloatkey.h"
#include "gamebryo/corelibs/nianimation/nistepfloatkey.local.h"

extern int NiStepFloatKeyautoloaderresult;

NiStepFloatKeyautoloader::NiStepFloatKeyautoloader() {
    NiStepFloatKeyautoloaderresult = NiStepFloatKey::RegisterLoader();
}

void NiStepFloatKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    SetInterpFunction(eContent, eType, Interpolate);
    SetCurvatureFunction(eContent, eType, 0);
    SetEqualFunction(eContent, eType, Equal);
    SetInterpD1Function(eContent, eType, 0);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInterpD2Function(eContent, eType, 0);
    SetInsertFunction(eContent, eType, Insert);
}

void NiStepFloatKey::FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char) {
}

void NiStepFloatKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}
