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
    SetInterpFunction(eContent, eType, Interpolate);
    SetCurvatureFunction(eContent, eType, 0);
    SetEqualFunction(eContent, eType, Equal);
    SetInterpD1Function(eContent, eType, 0);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInterpD2Function(eContent, eType, 0);
    SetInsertFunction(eContent, eType, Insert);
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

void NiTCBRotKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i) {
        NiTCBRotKey *record = &static_cast<NiTCBRotKey *>(pkKeys)[i];
        NiRotKey::SaveBinary(stream, record);
        NiBinaryStream *stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record->m_fTension);
        stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record->m_fContinuity);
        stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record->m_fBias);
    }
}

void NiTCBRotKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiRotKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkKey[5]);
    NiStreamSaveBinary(stream, pkKey[6]);
    NiStreamSaveBinary(stream, pkKey[7]);
}
