#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilinrotkey.h"
#include "gamebryo/corelibs/nianimation/nilinrotkey.local.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiLinRotKeyautoloaderresult;

NiLinRotKeyautoloader::NiLinRotKeyautoloader() {
    NiLinRotKeyautoloaderresult = NiLinRotKey::RegisterLoader();
}

int NiLinRotKey::RegisterLoader() {
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[13] = CreateFromStream;
    ms_keysizes[13] = 20;
    ms_saves[13] = SaveToStream;
    ms_curves[13] = 0;
    ms_copies[13] = Copy;
    ms_interpd1s[13] = 0;
    ms_arrays[13] = CreateArray;
    ms_interpd2s[13] = 0;
    ms_deletes[13] = DeleteArray;
    ms_interps[13] = Interpolate;
    ms_equals[13] = Equal;
    ms_fillderived[13] = FillDerivedVals;
    ms_inserts[13] = Insert;
    return 1;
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

void NiLinRotKey::FillDerivedVals(NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned char ucSize) {
    NiRotKey::FillDerivedVals(pkKeys, uiNumKeys, ucSize);
}

void NiLinRotKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    pkNewKey->SetTime(pkOrigKey->GetTime());
    pkNewKey[1].SetTime(pkOrigKey[1].GetTime());
    pkNewKey[2].SetTime(pkOrigKey[2].GetTime());
    pkNewKey[3].SetTime(pkOrigKey[3].GetTime());
    pkNewKey[4].SetTime(pkOrigKey[4].GetTime());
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

NiAnimationKey *NiLinRotKey::CreateFromStream(NiStream &stream, unsigned int uiNumKeys) {
    NiLinRotKey *pkLinRotKeys = new NiLinRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ++ui)
        pkLinRotKeys[ui].LoadBinary(stream);
    return pkLinRotKeys;
}

void NiLinRotKey::LoadBinary(NiStream &stream) {
    NiRotKey::LoadBinary(stream);
}

void NiLinRotKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiRotKey::SaveBinary(stream, &static_cast<NiLinRotKey *>(pkKeys)[i]);
}

void NiLinRotKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiRotKey::SaveBinary(stream, pkKey);
}
