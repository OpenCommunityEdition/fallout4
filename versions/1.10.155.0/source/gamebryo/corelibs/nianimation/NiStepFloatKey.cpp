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

void NiStepFloatKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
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
