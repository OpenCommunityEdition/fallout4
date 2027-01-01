#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nianimation/nistepboolkey.h"
#include "gamebryo/corelibs/nianimation/nistepboolkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiStepBoolKeyautoloaderresult;

NiStepBoolKeyautoloader::NiStepBoolKeyautoloader() {
    NiStepBoolKeyautoloaderresult = NiStepBoolKey::RegisterLoader();
}

int NiStepBoolKey::RegisterLoader() {
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[35] = CreateFromStream;
    ms_keysizes[35] = 8;
    ms_saves[35] = SaveToStream;
    ms_curves[35] = 0;
    ms_copies[35] = Copy;
    ms_interpd1s[35] = 0;
    ms_arrays[35] = CreateArray;
    ms_interpd2s[35] = 0;
    ms_deletes[35] = DeleteArray;
    ms_interps[35] = Interpolate;
    ms_equals[35] = Equal;
    ms_fillderived[35] = FillDerivedVals;
    ms_inserts[35] = Insert;
    return 1;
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

void NiStepBoolKey::Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    if (fTime < 1.0f)
        *static_cast<unsigned char *>(pResult) = static_cast<const NiStepBoolKey *>(pKey0)->m_bBool;
    else
        *static_cast<unsigned char *>(pResult) = static_cast<const NiStepBoolKey *>(pKey1)->m_bBool;
}

void NiStepBoolKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    pkNewKey->SetTime(pkOrigKey->GetTime());
    static_cast<NiStepBoolKey *>(pkNewKey)->m_bBool = static_cast<const NiStepBoolKey *>(pkOrigKey)->m_bBool;
}

void NiStepBoolKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiStepBoolKey::LoadBinary(NiStream &stream) {
    NiBoolKey::LoadBinary(stream);
}

void NiStepBoolKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiBoolKey::SaveBinary(stream, &static_cast<NiStepBoolKey *>(pkKeys)[i]);
}

void NiStepBoolKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiBoolKey::SaveBinary(stream, pkKey);
}
