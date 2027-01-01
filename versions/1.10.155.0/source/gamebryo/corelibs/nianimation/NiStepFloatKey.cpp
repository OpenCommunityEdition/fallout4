#include <string.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/nistepfloatkey.h"
#include "gamebryo/corelibs/nianimation/nistepfloatkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiStepFloatKeyautoloaderresult;

NiStepFloatKeyautoloader::NiStepFloatKeyautoloader() {
    NiStepFloatKeyautoloaderresult = NiStepFloatKey::RegisterLoader();
}

int NiStepFloatKey::RegisterLoader() {
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[5] = CreateFromStream;
    ms_keysizes[5] = 8;
    ms_saves[5] = SaveToStream;
    ms_curves[5] = 0;
    ms_copies[5] = Copy;
    ms_interpd1s[5] = 0;
    ms_arrays[5] = CreateArray;
    ms_interpd2s[5] = 0;
    ms_deletes[5] = DeleteArray;
    ms_interps[5] = Interpolate;
    ms_equals[5] = Equal;
    ms_fillderived[5] = FillDerivedVals;
    ms_inserts[5] = Insert;
    return 1;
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

bool NiStepFloatKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    return NiFloatKey::Equal(key0, key1);
}

void NiStepFloatKey::Interpolate(float fTime, const NiAnimationKey *pkKey0, const NiAnimationKey *pkKey1, void *pvResult) {
    if (fTime < 1.0f)
        static_cast<NiStepFloatKey *>(pvResult)->SetTime(pkKey0[1].GetTime());
    else
        static_cast<NiStepFloatKey *>(pvResult)->SetTime(pkKey1[1].GetTime());
}

void NiStepFloatKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    pkNewKey->SetTime(pkOrigKey->GetTime());
    pkNewKey[1].SetTime(pkOrigKey[1].GetTime());
}

void NiStepFloatKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

bool NiStepFloatKey::Insert(float fTime, NiAnimationKey *&pkKeys, unsigned int &uiNumKeys) {
    unsigned int uiInsertAt = 0;
    NiAnimationKey *pkOldKeys = pkKeys;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, 8)) {
        NiStepFloatKey *pkNewKeys = new NiStepFloatKey[uiNumKeys + 1];
        unsigned int uiDestSize = static_cast<unsigned __int64>(uiNumKeys + 1) * 8;
        BSmemcpy(pkNewKeys, uiDestSize, pkOldKeys, static_cast<unsigned __int64>(uiInsertAt) * 8);
        if (uiNumKeys > uiInsertAt) {
            unsigned int uiSize = static_cast<unsigned __int64>(uiNumKeys - uiInsertAt) * 8;
            BSmemcpy(&pkNewKeys[uiInsertAt + 1], uiSize, &static_cast<NiStepFloatKey *>(pkOldKeys)[uiInsertAt], uiSize);
        }
        float f = GenInterpDefault(fTime, static_cast<NiFloatKey *>(pkOldKeys), STEPKEY, uiNumKeys, 8);
        NiStepFloatKey *pkStepFloatKeys = &pkNewKeys[uiInsertAt];
        pkStepFloatKeys->m_fTime = fTime;
        pkStepFloatKeys->m_fValue = f;
        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}

NiAnimationKey *NiStepFloatKey::CreateFromStream(NiStream &stream, unsigned int uiNumKeys) {
    NiStepFloatKey *pkStepFloatKeys = new NiStepFloatKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ++ui)
        pkStepFloatKeys[ui].LoadBinary(stream);
    return pkStepFloatKeys;
}

void NiStepFloatKey::LoadBinary(NiStream &stream) {
    NiFloatKey::LoadBinary(stream);
}

void NiStepFloatKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiFloatKey::SaveBinary(stream, &static_cast<NiStepFloatKey *>(pkKeys)[i]);
}

void NiStepFloatKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiFloatKey::SaveBinary(stream, pkKey);
}
