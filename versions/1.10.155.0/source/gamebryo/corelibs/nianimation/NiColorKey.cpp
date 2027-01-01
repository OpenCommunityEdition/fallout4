#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.local.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiColorKeyautoloaderresult;

NiColorKeyautoloader::NiColorKeyautoloader() {
    NiColorKeyautoloaderresult = NiColorKey::RegisterLoader();
}

NiColorA NiColorKey::ms_kDefault = NiColorA::BLACK;

void NiColorKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = 0;
}

NiColorA NiColorKey::GenInterpDefault(float fTime, NiColorKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys,
    unsigned char ucSize) {
    if (uiNumKeys) {
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->m_fTime)
            return pkKeys->GetKeyAt(0, ucSize)->m_Color;
        if (fTime > pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->m_fTime)
            return pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->m_Color;
        unsigned int uiLastIdx = 0;
        return GenInterp(fTime, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
    }
    return ms_kDefault;
}

bool NiColorKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    if (!NiAnimationKey::Equal(key0, key1))
        return false;
    return static_cast<const NiColorKey &>(key0).m_Color == static_cast<const NiColorKey &>(key1).m_Color;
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
