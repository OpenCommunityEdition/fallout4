#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.local.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiRotKeyautoloaderresult;

NiRotKeyautoloader::NiRotKeyautoloader() {
    NiRotKeyautoloaderresult = NiRotKey::RegisterLoader();
}

int NiRotKey::RegisterLoader() {
    static bool bRegistered = false;
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_loaders[12] = CreateFromStream;
    ms_keysizes[12] = 20;
    ms_saves[12] = SaveToStream;
    ms_curves[12] = 0;
    ms_copies[12] = Copy;
    ms_interpd1s[12] = 0;
    ms_arrays[12] = CreateArray;
    ms_interpd2s[12] = 0;
    ms_deletes[12] = DeleteArray;
    ms_inserts[12] = 0;
    ms_interps[12] = Interpolate;
    ms_equals[12] = Equal;
    ms_fillderived[12] = FillDerivedVals;
    return 1;
}

void NiRotKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    ms_interps[eType + eContent * 3 * 2] = Interpolate;
    ms_curves[eType + eContent * 3 * 2] = 0;
    ms_equals[eType + eContent * 3 * 2] = Equal;
    ms_interpd1s[eType + eContent * 3 * 2] = 0;
    ms_interpd2s[eType + eContent * 3 * 2] = 0;
    ms_inserts[eType + eContent * 3 * 2] = 0;
    ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
}

void NiRotKey::SetDefault(const NiQuaternion &kDefault) {
    ms_kDefault = kDefault;
}

NiAnimationKey *NiRotKey::CreateFromStream(NiStream &, unsigned int) {
    return 0;
}

void NiRotKey::LoadBinary(NiStream &stream) {
    NiAnimationKey::LoadBinary(stream);
    m_quat.LoadBinary(stream);
}

void NiRotKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}

void NiRotKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiAnimationKey::SaveBinary(stream, pkKey);
    static_cast<NiRotKey *>(pkKey)->m_quat.SaveBinary(stream);
}
