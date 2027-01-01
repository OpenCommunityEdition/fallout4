#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibezfloatkey.h"
#include "gamebryo/corelibs/nianimation/nibezfloatkey.local.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern int NiBezFloatKeyautoloaderresult;

NiBezFloatKeyautoloader::NiBezFloatKeyautoloader() {
    NiBezFloatKeyautoloaderresult = NiBezFloatKey::RegisterLoader();
}

void NiBezFloatKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

void NiBezFloatKey::FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char) {
}

void NiBezFloatKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiBezFloatKey::LoadBinary(NiStream &stream) {
    NiFloatKey::LoadBinary(stream);
    NiBinaryStream *pBinaryStream = &stream.Istr();
    unsigned __int64 read = pBinaryStream->Read(&m_fInTan, 4);
    NiBinaryStream *pBinaryStream2 = &stream.Istr();
    unsigned __int64 callResult3 = pBinaryStream2->Read(&m_fOutTan, 4);
}

void NiBezFloatKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i) {
        NiBezFloatKey *record = &static_cast<NiBezFloatKey *>(pkKeys)[i];
        NiFloatKey::SaveBinary(stream, record);
        NiBinaryStream *stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record->m_fInTan);
        stream2 = &stream.Ostr();
        NiStreamSaveBinary(stream, record->m_fOutTan);
    }
}

void NiBezFloatKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiFloatKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkKey[2]);
    NiStreamSaveBinary(stream, pkKey[3]);
}
