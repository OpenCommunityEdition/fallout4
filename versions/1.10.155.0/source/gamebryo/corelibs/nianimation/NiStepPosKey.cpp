#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nianimation/nistepposkey.h"
#include "gamebryo/corelibs/nianimation/nistepposkey.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiStepPosKeyautoloaderresult;

NiStepPosKeyautoloader::NiStepPosKeyautoloader() {
    NiStepPosKeyautoloaderresult = NiStepPosKey::RegisterLoader();
}

int NiStepPosKey::RegisterLoader() {
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_keysizes[11] = 16;
    ms_loaders[11] = CreateFromStream;
    ms_saves[11] = SaveToStream;
    ms_copies[11] = Copy;
    ms_arrays[11] = CreateArray;
    ms_deletes[11] = DeleteArray;
    ms_curves[11] = ComputeMaxCurvature;
    ms_interps[11] = Interpolate;
    ms_interpd1s[11] = InterpolateD1;
    ms_interpd2s[11] = InterpolateD2;
    ms_equals[11] = Equal;
    ms_fillderived[11] = FillDerivedVals;
    ms_inserts[11] = Insert;
    return 1;
}

void NiStepPosKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = ComputeMaxCurvature;
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = InterpolateD1;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = InterpolateD2;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

float NiStepPosKey::ComputeMaxCurvature(NiAnimationKey *, unsigned int) {
    return 0.0f;
}

void NiStepPosKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    pkNewKey->SetTime(pkOrigKey->GetTime());
    pkNewKey[1].SetTime(pkOrigKey[1].GetTime());
    pkNewKey[2].SetTime(pkOrigKey[2].GetTime());
    pkNewKey[3].SetTime(pkOrigKey[3].GetTime());
}

void NiStepPosKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiStepPosKey::Interpolate(float fTime, const NiAnimationKey *pkKey0, const NiAnimationKey *pkKey1, void *pvResult) {
    if (fTime < 1.0f)
        *static_cast<NiPoint3 *>(pvResult) = static_cast<const NiStepPosKey *>(pkKey0)->m_Pos;
    else
        *static_cast<NiPoint3 *>(pvResult) = static_cast<const NiStepPosKey *>(pkKey1)->m_Pos;
}

void NiStepPosKey::InterpolateD1(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    *static_cast<NiPoint3 *>(pResult) = static_cast<const NiStepPosKey *>(pKey0)->m_Pos - *reinterpret_cast<const NiPoint3A *>(&pKey1[1]);
}

NiAnimationKey *NiStepPosKey::CreateFromStream(NiStream &stream, unsigned int uiNumKeys) {
    NiStepPosKey *pkStepPosKeys = new NiStepPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ++ui)
        pkStepPosKeys[ui].LoadBinary(stream);
    return pkStepPosKeys;
}

void NiStepPosKey::LoadBinary(NiStream &stream) {
    NiPosKey::LoadBinary(stream);
}

void NiStepPosKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiPosKey::SaveBinary(stream, &pkKeys[i * 4]);
}

void NiStepPosKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiPosKey::SaveBinary(stream, pkKey);
}
