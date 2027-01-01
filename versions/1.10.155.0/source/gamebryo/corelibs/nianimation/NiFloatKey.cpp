#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern int NiFloatKeyautoloaderresult;

NiFloatKeyautoloader::NiFloatKeyautoloader() {
    NiFloatKeyautoloaderresult = NiFloatKey::RegisterLoader();
}

void NiFloatKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
}

void NiFloatKey::Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *) {
}

void NiFloatKey::SetDefault(float fDefault) {
    ms_fDefault = fDefault;
}

NiAnimationKey *NiFloatKey::CreateFromStream(NiStream &, unsigned int) {
    return 0;
}

void NiFloatKey::LoadBinary(NiStream &stream) {
    NiAnimationKey::LoadBinary(stream);
    NiBinaryStream *pBinaryStream = &stream.Istr();
    pBinaryStream->Read(&m_fValue, 4);
}

void NiFloatKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}

void NiFloatKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiAnimationKey::SaveBinary(stream, pkKey);
    NiStreamSaveBinary(stream, pkKey[1]);
}
