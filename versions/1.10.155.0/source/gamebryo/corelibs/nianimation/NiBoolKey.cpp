#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nianimation/niboolkey.local.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiBoolKeyautoloaderresult;
extern bool bRegistered;

NiBoolKeyautoloader::NiBoolKeyautoloader() {
    NiBoolKeyautoloaderresult = NiBoolKey::RegisterLoader();
}

int NiBoolKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_keysizes[30] = 8;
    ms_loaders[30] = CreateFromStream;
    ms_inserts[30] = 0;
    ms_saves[30] = SaveToStream;
    ms_copies[30] = Copy;
    ms_arrays[30] = CreateArray;
    ms_deletes[30] = DeleteArray;
    ms_curves[30] = ComputeMaxCurvature;
    ms_interps[30] = Interpolate;
    ms_interpd1s[30] = InterpolateD1;
    ms_interpd2s[30] = InterpolateD2;
    ms_equals[30] = Equal;
    ms_fillderived[30] = FillDerivedVals;
    return 1;
}

void NiBoolKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = ComputeMaxCurvature;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = 0;
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = InterpolateD1;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = InterpolateD2;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
}

void NiBoolKey::SetDefault(bool bDefault) {
    ms_bDefault = bDefault;
}

bool NiBoolKey::Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) {
    if (!NiAnimationKey::Equal(key0, key1))
        return false;
    return static_cast<const NiBoolKey &>(key0).m_bBool == static_cast<const NiBoolKey &>(key1).m_bBool;
}

NiAnimationKey *NiBoolKey::CreateFromStream(NiStream &, unsigned int) {
    return 0;
}

void NiBoolKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
}
