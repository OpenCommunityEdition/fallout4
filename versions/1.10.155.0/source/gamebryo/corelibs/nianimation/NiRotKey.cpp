#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.local.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiRotKeyautoloaderresult;

NiRotKeyautoloader::NiRotKeyautoloader() {
    NiRotKeyautoloaderresult = NiRotKey::RegisterLoader();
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

void NiRotKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}
