#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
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

bool NiLinFloatKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    return NiFloatKey::Equal(key0, key1);
}

void NiLinFloatKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiLinFloatKey::LoadBinary(NiStream &stream) {
    NiFloatKey::LoadBinary(stream);
}

void NiLinFloatKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiFloatKey::SaveBinary(stream, &static_cast<NiLinFloatKey *>(pkKeys)[i]);
}

void NiLinFloatKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiFloatKey::SaveBinary(stream, pkKey);
}
