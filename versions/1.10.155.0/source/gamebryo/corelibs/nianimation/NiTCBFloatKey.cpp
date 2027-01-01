#include <string.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/nitcbfloatkey.h"
#include "gamebryo/corelibs/nianimation/nitcbfloatkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern bool bRegistered;
extern int NiTCBFloatKeyautoloaderresult;

NiTCBFloatKeyautoloader::NiTCBFloatKeyautoloader() {
    NiTCBFloatKeyautoloaderresult = NiTCBFloatKey::RegisterLoader();
}

int NiTCBFloatKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[3] = CreateFromStream;
    ms_keysizes[3] = 28;
    ms_saves[3] = SaveToStream;
    ms_curves[3] = 0;
    ms_copies[3] = Copy;
    ms_interpd1s[3] = 0;
    ms_arrays[3] = CreateArray;
    ms_interpd2s[3] = 0;
    ms_deletes[3] = DeleteArray;
    ms_interps[3] = Interpolate;
    ms_equals[3] = Equal;
    ms_fillderived[3] = FillDerivedVals;
    ms_inserts[3] = Insert;
    return 1;
}

void NiTCBFloatKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

bool NiTCBFloatKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    if (!NiFloatKey::Equal(key0, key1))
        return false;
    return static_cast<const NiTCBFloatKey &>(key0).m_fTension == static_cast<const NiTCBFloatKey &>(key1).m_fTension
        && static_cast<const NiTCBFloatKey &>(key0).m_fContinuity == static_cast<const NiTCBFloatKey &>(key1).m_fContinuity
        && static_cast<const NiTCBFloatKey &>(key0).m_fBias == static_cast<const NiTCBFloatKey &>(key1).m_fBias
        && static_cast<const NiTCBFloatKey &>(key0).m_fDS == static_cast<const NiTCBFloatKey &>(key1).m_fDS
        && static_cast<const NiTCBFloatKey &>(key0).m_fDD == static_cast<const NiTCBFloatKey &>(key1).m_fDD;
}

void NiTCBFloatKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    pkNewKey->SetTime(pkOrigKey->GetTime());
    pkNewKey[1].SetTime(pkOrigKey[1].GetTime());
    pkNewKey[2].SetTime(pkOrigKey[2].GetTime());
    pkNewKey[3].SetTime(pkOrigKey[3].GetTime());
    pkNewKey[4].SetTime(pkOrigKey[4].GetTime());
    pkNewKey[5].SetTime(pkOrigKey[5].GetTime());
    pkNewKey[6].SetTime(pkOrigKey[6].GetTime());
}

void NiTCBFloatKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

bool NiTCBFloatKey::Insert(float fTime, NiAnimationKey *&pkKeys, unsigned int &uiNumKeys) {
    NiAnimationKey *oldKeys = pkKeys;
    unsigned int uiInsertAt = 0;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, 28)) {
        NiTCBFloatKey *pkTCBFloatKeys = new NiTCBFloatKey[uiNumKeys + 1];
        unsigned int uiDestSize = static_cast<unsigned __int64>(uiNumKeys + 1) * 28;
        BSmemcpy(pkTCBFloatKeys, uiDestSize, oldKeys, static_cast<unsigned __int64>(uiInsertAt) * 28);
        if (uiNumKeys > uiInsertAt) {
            uiDestSize = static_cast<unsigned __int64>(uiNumKeys - uiInsertAt) * 28;
            BSmemcpy(&pkTCBFloatKeys[uiInsertAt + 1], uiDestSize, &static_cast<NiTCBFloatKey *>(oldKeys)[uiInsertAt], uiDestSize);
        }
        float f = GenInterpDefault(fTime, static_cast<NiFloatKey *>(oldKeys), TCBKEY, uiNumKeys, 28);
        NiTCBFloatKey *pkNewKey = &pkTCBFloatKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = f;
        pkNewKey->m_fTension = 0.0f;
        pkNewKey->m_fContinuity = 0.0f;
        pkNewKey->m_fBias = 0.0f;
        ++uiNumKeys;
        delete[] oldKeys;
        pkKeys = pkTCBFloatKeys;
        FillDerivedVals(pkKeys, uiNumKeys, 28);
        return true;
    }
    return false;
}

void NiTCBFloatKey::LoadBinary(NiStream &stream) {
    NiFloatKey::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fTension);
    NiStreamLoadBinary(stream, m_fContinuity);
    NiStreamLoadBinary(stream, m_fBias);
}

void NiTCBFloatKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiFloatKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkKey[2]);
    NiStreamSaveBinary(stream, pkKey[3]);
    NiStreamSaveBinary(stream, pkKey[4]);
}
