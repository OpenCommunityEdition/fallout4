#include <string.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nianimation/nitcbposkey.h"
#include "gamebryo/corelibs/nianimation/nitcbposkey.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern int NiTCBPosKeyautoloaderresult;
extern bool bRegistered;

NiTCBPosKeyautoloader::NiTCBPosKeyautoloader() {
    NiTCBPosKeyautoloaderresult = NiTCBPosKey::RegisterLoader();
}

int NiTCBPosKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_keysizes[9] = 76;
    ms_loaders[9] = CreateFromStream;
    ms_saves[9] = SaveToStream;
    ms_copies[9] = Copy;
    ms_arrays[9] = CreateArray;
    ms_deletes[9] = DeleteArray;
    ms_curves[9] = ComputeMaxCurvature;
    ms_interps[9] = Interpolate;
    ms_interpd1s[9] = InterpolateD1;
    ms_interpd2s[9] = InterpolateD2;
    ms_equals[9] = Equal;
    ms_fillderived[9] = FillDerivedVals;
    ms_inserts[9] = Insert;
    return 1;
}

void NiTCBPosKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = ComputeMaxCurvature;
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = InterpolateD1;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = InterpolateD2;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

bool NiTCBPosKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    if (!NiPosKey::Equal(key0, key1))
        return false;
    return static_cast<const NiTCBPosKey &>(key0).m_fTension == static_cast<const NiTCBPosKey &>(key1).m_fTension
        && static_cast<const NiTCBPosKey &>(key0).m_fContinuity == static_cast<const NiTCBPosKey &>(key1).m_fContinuity
        && static_cast<const NiTCBPosKey &>(key0).m_fBias == static_cast<const NiTCBPosKey &>(key1).m_fBias
        && static_cast<const NiTCBPosKey &>(key0).m_DS.x == static_cast<const NiTCBPosKey &>(key1).m_DS.x
        && static_cast<const NiTCBPosKey &>(key0).m_DS.y == static_cast<const NiTCBPosKey &>(key1).m_DS.y
        && static_cast<const NiTCBPosKey &>(key0).m_DS.z == static_cast<const NiTCBPosKey &>(key1).m_DS.z
        && static_cast<const NiTCBPosKey &>(key0).m_DD.x == static_cast<const NiTCBPosKey &>(key1).m_DD.x
        && static_cast<const NiTCBPosKey &>(key0).m_DD.y == static_cast<const NiTCBPosKey &>(key1).m_DD.y
        && static_cast<const NiTCBPosKey &>(key0).m_DD.z == static_cast<const NiTCBPosKey &>(key1).m_DD.z
        && static_cast<const NiTCBPosKey &>(key0).m_A.x == static_cast<const NiTCBPosKey &>(key1).m_A.x
        && static_cast<const NiTCBPosKey &>(key0).m_A.y == static_cast<const NiTCBPosKey &>(key1).m_A.y
        && static_cast<const NiTCBPosKey &>(key0).m_A.z == static_cast<const NiTCBPosKey &>(key1).m_A.z
        && static_cast<const NiTCBPosKey &>(key0).m_B.x == static_cast<const NiTCBPosKey &>(key1).m_B.x
        && static_cast<const NiTCBPosKey &>(key0).m_B.y == static_cast<const NiTCBPosKey &>(key1).m_B.y
        && static_cast<const NiTCBPosKey &>(key0).m_B.z == static_cast<const NiTCBPosKey &>(key1).m_B.z;
}

void NiTCBPosKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    *static_cast<NiTCBPosKey *>(pkNewKey) = *static_cast<const NiTCBPosKey *>(pkOrigKey);
}

void NiTCBPosKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

bool NiTCBPosKey::Insert(float fTime, NiAnimationKey *&pkKeys, unsigned int &uiNumKeys) {
    NiAnimationKey *oldKeys = pkKeys;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, uiInsertAt, 76)) {
        NiTCBPosKey *pkTCBPosKeys = new NiTCBPosKey[uiNumKeys + 1];
        unsigned int uiDestSize = static_cast<unsigned __int64>(uiNumKeys + 1) * 76;
        BSmemcpy(pkTCBPosKeys, uiDestSize, oldKeys, static_cast<unsigned __int64>(uiInsertAt) * 76);
        if (uiNumKeys > uiInsertAt) {
            uiDestSize = static_cast<unsigned __int64>(uiNumKeys - uiInsertAt) * 76;
            BSmemcpy(&pkTCBPosKeys[uiInsertAt + 1], uiDestSize, &static_cast<NiTCBPosKey *>(oldKeys)[uiInsertAt], uiDestSize);
        }
        NiPoint3 kPt = GenInterpDefault(fTime, static_cast<NiPosKey *>(oldKeys), TCBKEY, uiNumKeys, 76);
        NiTCBPosKey *pkNewKey = &pkTCBPosKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Pos = kPt;
        pkNewKey->m_fTension = 0.0f;
        pkNewKey->m_fContinuity = 0.0f;
        pkNewKey->m_fBias = 0.0f;
        uiNumKeys++;
        delete[] oldKeys;
        pkKeys = pkTCBPosKeys;
        FillDerivedVals(pkKeys, uiNumKeys, 76);
        return true;
    } else {
        return false;
    }
}

NiAnimationKey *NiTCBPosKey::CreateFromStream(NiStream &stream, unsigned int uiNumKeys) {
    NiTCBPosKey *pkTCBPosKeys = new NiTCBPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ++ui)
        pkTCBPosKeys[ui].LoadBinary(stream);
    return pkTCBPosKeys;
}

void NiTCBPosKey::LoadBinary(NiStream &stream) {
    NiPosKey::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fTension);
    NiStreamLoadBinary(stream, m_fContinuity);
    NiStreamLoadBinary(stream, m_fBias);
}

void NiTCBPosKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiPosKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkKey[4]);
    NiStreamSaveBinary(stream, pkKey[5]);
    NiStreamSaveBinary(stream, pkKey[6]);
}
