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

void NiTCBFloatKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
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
