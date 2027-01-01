#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nianimation/nistepcolorkey.h"
#include "gamebryo/corelibs/nianimation/nistepcolorkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiStepColorKeyautoloaderresult;

NiStepColorKeyautoloader::NiStepColorKeyautoloader() {
    NiStepColorKeyautoloaderresult = NiStepColorKey::RegisterLoader();
}

int NiStepColorKey::RegisterLoader() {
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[23] = CreateFromStream;
    ms_keysizes[23] = 20;
    ms_saves[23] = SaveToStream;
    ms_curves[23] = 0;
    ms_copies[23] = Copy;
    ms_interpd1s[23] = 0;
    ms_arrays[23] = CreateArray;
    ms_interpd2s[23] = 0;
    ms_deletes[23] = DeleteArray;
    ms_fillderived[23] = 0;
    ms_interps[23] = Interpolate;
    ms_equals[23] = Equal;
    ms_inserts[23] = Insert;
    return 1;
}

void NiStepColorKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

NiAnimationKey *NiStepColorKey::CreateArray(unsigned int uiNumKeys) {
    return new NiStepColorKey[uiNumKeys];
}

void NiStepColorKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiStepColorKey::LoadBinary(NiStream &kStream) {
    NiColorKey::LoadBinary(kStream);
}

void NiStepColorKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiColorKey::SaveBinary(stream, &pkKeys[i * 5]);
}

void NiStepColorKey::SaveBinary(NiStream &kStream, NiAnimationKey *pkKey) {
    NiColorKey::SaveBinary(kStream, pkKey);
}
