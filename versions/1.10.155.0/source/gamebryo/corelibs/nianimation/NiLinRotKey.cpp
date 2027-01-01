#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilinrotkey.h"
#include "gamebryo/corelibs/nianimation/nilinrotkey.local.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

extern int NiLinRotKeyautoloaderresult;

NiLinRotKeyautoloader::NiLinRotKeyautoloader() {
    NiLinRotKeyautoloaderresult = NiLinRotKey::RegisterLoader();
}

void NiLinRotKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    SetInterpFunction(eContent, eType, Interpolate);
    SetCurvatureFunction(eContent, eType, 0);
    SetEqualFunction(eContent, eType, Equal);
    SetInterpD1Function(eContent, eType, 0);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInterpD2Function(eContent, eType, 0);
    SetInsertFunction(eContent, eType, Insert);
}

void NiLinRotKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiLinRotKey::Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    static_cast<NiQuaternion *>(pResult)->Slerp(fTime, static_cast<const NiLinRotKey *>(pKey0)->GetQuaternion(),
        static_cast<const NiLinRotKey *>(pKey1)->GetQuaternion());
}
