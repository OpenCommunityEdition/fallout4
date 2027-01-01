#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nianimation/nitcbposkey.h"
#include "gamebryo/corelibs/nianimation/nitcbposkey.local.h"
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

void NiTCBPosKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    *static_cast<NiTCBPosKey *>(pkNewKey) = *static_cast<const NiTCBPosKey *>(pkOrigKey);
}

void NiTCBPosKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiTCBPosKey::LoadBinary(NiStream &stream) {
    NiPosKey::LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fTension);
    NiStreamLoadBinary(stream, m_fContinuity);
    NiStreamLoadBinary(stream, m_fBias);
}

void NiTCBPosKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i) {
        NiTCBPosKey *record = &static_cast<NiTCBPosKey *>(pkKeys)[i];
        NiPosKey::SaveBinary(stream, record);
        NiBinaryStream *stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record->m_fTension);
        stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record->m_fContinuity);
        stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record->m_fBias);
    }
}

void NiTCBPosKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiPosKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkKey[4]);
    NiStreamSaveBinary(stream, pkKey[5]);
    NiStreamSaveBinary(stream, pkKey[6]);
}
