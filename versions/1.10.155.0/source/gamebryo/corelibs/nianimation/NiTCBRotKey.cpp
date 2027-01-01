#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nianimation/nitcbrotkey.h"
#include "gamebryo/corelibs/nianimation/nitcbrotkey.local.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern int NiTCBRotKeyautoloaderresult;

NiTCBRotKeyautoloader::NiTCBRotKeyautoloader() {
    NiTCBRotKeyautoloaderresult = NiTCBRotKey::RegisterLoader();
}

void NiTCBRotKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

bool NiTCBRotKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    if (!NiRotKey::Equal(key0, key1))
        return false;
    return static_cast<const NiTCBRotKey &>(key0).m_fTension == static_cast<const NiTCBRotKey &>(key1).m_fTension
        && static_cast<const NiTCBRotKey &>(key0).m_fContinuity == static_cast<const NiTCBRotKey &>(key1).m_fContinuity
        && static_cast<const NiTCBRotKey &>(key0).m_fBias == static_cast<const NiTCBRotKey &>(key1).m_fBias
        && static_cast<const NiTCBRotKey &>(key0).m_A == static_cast<const NiTCBRotKey &>(key1).m_A
        && static_cast<const NiTCBRotKey &>(key0).m_B == static_cast<const NiTCBRotKey &>(key1).m_B;
}

void NiTCBRotKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    *static_cast<NiTCBRotKey *>(pkNewKey) = *static_cast<const NiTCBRotKey *>(pkOrigKey);
}

NiAnimationKey *NiTCBRotKey::CreateArray(unsigned int uiNumKeys) {
    return new NiTCBRotKey[uiNumKeys];
}

void NiTCBRotKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *block = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(block);
    }
}

void NiTCBRotKey::Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult) {
    static_cast<NiQuaternion *>(pResult)->Squad(fTime, static_cast<const NiTCBRotKey *>(pKey0)->m_quat,
        static_cast<const NiTCBRotKey *>(pKey0)->m_A, static_cast<const NiTCBRotKey *>(pKey1)->m_B,
        static_cast<const NiTCBRotKey *>(pKey1)->m_quat);
}

void NiTCBRotKey::LoadBinary(NiStream &stream) {
    NiRotKey::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fTension);
    NiStreamLoadBinary(stream, m_fContinuity);
    NiStreamLoadBinary(stream, m_fBias);
}

void NiTCBRotKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiRotKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkKey[5]);
    NiStreamSaveBinary(stream, pkKey[6]);
    NiStreamSaveBinary(stream, pkKey[7]);
}
