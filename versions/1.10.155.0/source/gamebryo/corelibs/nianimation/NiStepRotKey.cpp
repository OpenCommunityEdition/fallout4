#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nianimation/nisteprotkey.h"
#include "gamebryo/corelibs/nianimation/nisteprotkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiStepRotKeyautoloaderresult;

NiStepRotKeyautoloader::NiStepRotKeyautoloader() {
    NiStepRotKeyautoloaderresult = NiStepRotKey::RegisterLoader();
}

int NiStepRotKey::RegisterLoader() {
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[17] = CreateFromStream;
    ms_keysizes[17] = 20;
    ms_saves[17] = SaveToStream;
    ms_curves[17] = 0;
    ms_copies[17] = Copy;
    ms_interpd1s[17] = 0;
    ms_arrays[17] = CreateArray;
    ms_interpd2s[17] = 0;
    ms_deletes[17] = DeleteArray;
    ms_interps[17] = Interpolate;
    ms_equals[17] = Equal;
    ms_fillderived[17] = FillDerivedVals;
    ms_inserts[17] = Insert;
    return 1;
}

void NiStepRotKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

void NiStepRotKey::FillDerivedVals(NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned char ucSize) {
    NiRotKey::FillDerivedVals(pkKeys, uiNumKeys, ucSize);
}

void NiStepRotKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    pkNewKey->SetTime(pkOrigKey->GetTime());
    pkNewKey[1].SetTime(pkOrigKey[1].GetTime());
    pkNewKey[2].SetTime(pkOrigKey[2].GetTime());
    pkNewKey[3].SetTime(pkOrigKey[3].GetTime());
    pkNewKey[4].SetTime(pkOrigKey[4].GetTime());
}

void NiStepRotKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiStepRotKey::LoadBinary(NiStream &stream) {
    NiRotKey::LoadBinary(stream);
}

void NiStepRotKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiRotKey::SaveBinary(stream, &static_cast<NiStepRotKey *>(pkKeys)[i]);
}

void NiStepRotKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiRotKey::SaveBinary(stream, pkKey);
}
