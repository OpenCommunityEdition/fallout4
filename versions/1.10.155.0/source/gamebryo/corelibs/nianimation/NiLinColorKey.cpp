#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nianimation/nilincolorkey.h"
#include "gamebryo/corelibs/nianimation/nilincolorkey.local.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiLinColorKeyautoloaderresult;
extern bool bRegistered;

NiLinColorKeyautoloader::NiLinColorKeyautoloader() {
    NiLinColorKeyautoloaderresult = NiLinColorKey::RegisterLoader();
}

int NiLinColorKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[19] = CreateFromStream;
    ms_keysizes[19] = 20;
    ms_saves[19] = SaveToStream;
    ms_curves[19] = 0;
    ms_copies[19] = Copy;
    ms_interpd1s[19] = 0;
    ms_arrays[19] = CreateArray;
    ms_interpd2s[19] = 0;
    ms_deletes[19] = DeleteArray;
    ms_fillderived[19] = 0;
    ms_interps[19] = Interpolate;
    ms_equals[19] = Equal;
    ms_inserts[19] = Insert;
    return 1;
}

void NiLinColorKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

void NiLinColorKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    pkNewKey->SetTime(pkOrigKey->GetTime());
    pkNewKey[1].SetTime(pkOrigKey[1].GetTime());
    pkNewKey[2].SetTime(pkOrigKey[2].GetTime());
    pkNewKey[3].SetTime(pkOrigKey[3].GetTime());
    pkNewKey[4].SetTime(pkOrigKey[4].GetTime());
}

NiAnimationKey *NiLinColorKey::CreateArray(unsigned int uiNumKeys) {
    return new NiLinColorKey[uiNumKeys];
}

void NiLinColorKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiLinColorKey::Interpolate(float fTime, const NiAnimationKey *pkKey0, const NiAnimationKey *pkKey1, void *pvResult) {
    *static_cast<NiColorA *>(pvResult) = static_cast<const NiLinColorKey *>(pkKey1)->m_Color * fTime + static_cast<const NiLinColorKey *>(pkKey0)->m_Color * (1.0f - fTime);
}

void NiLinColorKey::LoadBinary(NiStream &kStream) {
    NiColorKey::LoadBinary(kStream);
}

void NiLinColorKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiColorKey::SaveBinary(stream, &static_cast<NiLinColorKey *>(pkKeys)[i]);
}

void NiLinColorKey::SaveBinary(NiStream &kStream, NiAnimationKey *pkKey) {
    NiColorKey::SaveBinary(kStream, pkKey);
}
