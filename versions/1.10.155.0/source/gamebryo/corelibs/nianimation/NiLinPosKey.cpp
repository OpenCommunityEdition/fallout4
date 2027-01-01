#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilinposkey.h"
#include "gamebryo/corelibs/nianimation/nilinposkey.local.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiLinPosKeyautoloaderresult;
extern bool bRegistered;

NiLinPosKeyautoloader::NiLinPosKeyautoloader() {
    NiLinPosKeyautoloaderresult = NiLinPosKey::RegisterLoader();
}

int NiLinPosKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_keysizes[7] = 16;
    ms_loaders[7] = CreateFromStream;
    ms_saves[7] = SaveToStream;
    ms_copies[7] = Copy;
    ms_arrays[7] = CreateArray;
    ms_deletes[7] = DeleteArray;
    ms_curves[7] = ComputeMaxCurvature;
    ms_interps[7] = Interpolate;
    ms_interpd1s[7] = InterpolateD1;
    ms_interpd2s[7] = InterpolateD2;
    ms_equals[7] = Equal;
    ms_fillderived[7] = FillDerivedVals;
    ms_inserts[7] = Insert;
    return 1;
}

void NiLinPosKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = ComputeMaxCurvature;
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = InterpolateD1;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = InterpolateD2;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

float NiLinPosKey::ComputeMaxCurvature(NiAnimationKey *, unsigned int) {
    return 0.0f;
}

void NiLinPosKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    pkNewKey->SetTime(pkOrigKey->GetTime());
    pkNewKey[1].SetTime(pkOrigKey[1].GetTime());
    pkNewKey[2].SetTime(pkOrigKey[2].GetTime());
    pkNewKey[3].SetTime(pkOrigKey[3].GetTime());
}

void NiLinPosKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiLinPosKey::InterpolateD1(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    *static_cast<NiPoint3 *>(pResult) = static_cast<const NiLinPosKey *>(pKey1)->m_Pos - *reinterpret_cast<const NiPoint3A *>(&pKey0[1]);
}

NiAnimationKey *NiLinPosKey::CreateFromStream(NiStream &stream, unsigned int uiNumKeys) {
    NiLinPosKey *pkLinPosKeys = new NiLinPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ++ui)
        pkLinPosKeys[ui].LoadBinary(stream);
    return pkLinPosKeys;
}

void NiLinPosKey::LoadBinary(NiStream &stream) {
    NiPosKey::LoadBinary(stream);
}

void NiLinPosKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiPosKey::SaveBinary(stream, &pkKeys[i * 4]);
}

void NiLinPosKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiPosKey::SaveBinary(stream, pkKey);
}
