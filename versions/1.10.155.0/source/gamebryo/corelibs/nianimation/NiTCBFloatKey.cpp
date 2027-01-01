#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/nitcbfloatkey.h"
#include "gamebryo/corelibs/nianimation/nitcbfloatkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern int NiTCBFloatKeyautoloaderresult;
extern bool bRegistered;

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
    SetInterpFunction(eContent, eType, Interpolate);
    SetCurvatureFunction(eContent, eType, 0);
    SetEqualFunction(eContent, eType, Equal);
    SetInterpD1Function(eContent, eType, 0);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInterpD2Function(eContent, eType, 0);
    SetInsertFunction(eContent, eType, Insert);
}

void NiTCBFloatKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiTCBFloatKey::FillDerivedVals(NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned char ucSize) {
    if (uiNumKeys < 2)
        return;
    CalculateDVals(*static_cast<NiTCBFloatKey *>(pkKeys), 2.0f * pkKeys[1].GetTime() - pkKeys[8].GetTime(), pkKeys[8].GetTime(), 1.0f,
        1.0f);
    unsigned int uiNumKeysM1 = uiNumKeys - 1;
    for (unsigned int uiNumKeysM2 = 1; uiNumKeysM2 < uiNumKeysM1; ++uiNumKeysM2)
        CalculateDVals(static_cast<NiTCBFloatKey *>(pkKeys)[uiNumKeysM2],
            static_cast<NiTCBFloatKey *>(pkKeys)[uiNumKeysM2 - 1].m_fValue,
            static_cast<NiTCBFloatKey *>(pkKeys)[uiNumKeysM2 + 1].m_fValue,
            static_cast<NiTCBFloatKey *>(pkKeys)[uiNumKeysM2].GetTime() - static_cast<NiTCBFloatKey *>(pkKeys)[uiNumKeysM2 - 1].GetTime(), static_cast<NiTCBFloatKey *>(pkKeys)[uiNumKeysM2 + 1].GetTime() - static_cast<NiTCBFloatKey *>(pkKeys)[uiNumKeysM2].GetTime());
    unsigned int previous = uiNumKeys - 2;
    CalculateDVals(static_cast<NiTCBFloatKey *>(pkKeys)[uiNumKeysM1], static_cast<NiTCBFloatKey *>(pkKeys)[previous].m_fValue,
        static_cast<NiTCBFloatKey *>(pkKeys)[uiNumKeysM1].m_fValue * 2.0f - static_cast<NiTCBFloatKey *>(pkKeys)[previous].m_fValue,
        1.0f, 1.0f);
}

void NiTCBFloatKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    if (!uiNumKeys)
        return;
    unsigned __int64 written = uiNumKeys;
    NiAnimationKey *record = pkKeys;
    do {
        NiFloatKey::SaveBinary(stream, record);
        NiBinaryStream *stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record[2]);
        stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record[3]);
        stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record[4]);
        record += 7;
        --written;
    } while (written);
}

void NiTCBFloatKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiFloatKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkKey[2]);
    NiStreamSaveBinary(stream, pkKey[3]);
    NiStreamSaveBinary(stream, pkKey[4]);
}
