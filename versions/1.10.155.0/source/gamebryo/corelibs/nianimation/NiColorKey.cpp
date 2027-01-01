#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.local.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiColorKeyautoloaderresult;

NiColorKeyautoloader::NiColorKeyautoloader() {
    NiColorKeyautoloaderresult = NiColorKey::RegisterLoader();
}

void NiColorKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = 0;
}

NiAnimationKey *NiColorKey::CreateFromStream(NiStream &, unsigned int) {
    return 0;
}

void NiColorKey::LoadBinary(NiStream &stream) {
    NiAnimationKey::LoadBinary(stream);
    m_Color.LoadBinary(stream);
}

void NiColorKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}

void NiColorKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiAnimationKey::SaveBinary(stream, pkKey);
    static_cast<NiColorKey *>(pkKey)->m_Color.SaveBinary(stream);
}
