#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiPosKeyautoloaderresult;

NiPosKeyautoloader::NiPosKeyautoloader() {
    NiPosKeyautoloaderresult = NiPosKey::RegisterLoader();
}

float NiPosKey::ms_fSampleDelta = 1.0f / static_cast<float>(NiPosKey::ms_iSampleSize);

void NiPosKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = ComputeMaxCurvature;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = InterpolateD1;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = InterpolateD2;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
}

void NiPosKey::SetDefault(const NiPoint3 &kDefault) {
    ms_kDefault = kDefault;
}

bool NiPosKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    if (!NiAnimationKey::Equal(key0, key1))
        return false;
    return static_cast<const NiPosKey &>(key0).m_Pos == static_cast<const NiPosKey &>(key1).m_Pos;
}

NiAnimationKey *NiPosKey::CreateFromStream(NiStream &, unsigned int) {
    return 0;
}

void NiPosKey::LoadBinary(NiStream &stream) {
    NiAnimationKey::LoadBinary(stream);
    m_Pos.LoadBinary(stream);
}

void NiPosKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}

void NiPosKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiAnimationKey::SaveBinary(stream, pkKey);
    static_cast<NiPosKey *>(pkKey)->m_Pos.SaveBinary(stream);
}
