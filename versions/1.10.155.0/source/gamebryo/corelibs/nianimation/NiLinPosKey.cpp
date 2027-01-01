#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nilinposkey.h"
#include "gamebryo/corelibs/nianimation/nilinposkey.local.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiLinPosKeyautoloaderresult;
extern bool bRegistered;

NiLinPosKeyautoloader::NiLinPosKeyautoloader() {
    NiLinPosKeyautoloaderresult = NiLinPosKey::RegisterLoader();
}

int NiLinPosKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_keysizes[7] = 16;
    ms_loaders[7] = CreateFromStream;
    ms_saves[7] = SaveToStream;
    ms_copies[7] = Copy;
    ms_arrays[7] = CreateArray;
    ms_deletes[7] = DeleteArray;
    ms_curves[7] = ComputeMaxCurvature;
    ms_interps[7] = Interpolate;
    ms_interpd1s[7] = InterpolateD1;
    ms_interpd2s[7] = InterpolateD2;
    ms_equals[7] = Equal;
    ms_fillderived[7] = FillDerivedVals;
    ms_inserts[7] = Insert;
    return 1;
}

void NiLinPosKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = ComputeMaxCurvature;
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = InterpolateD1;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = InterpolateD2;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

float NiLinPosKey::ComputeMaxCurvature(NiAnimationKey *, unsigned int) {
    return 0.0f;
}

void NiLinPosKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiLinPosKey::LoadBinary(NiStream &stream) {
    NiPosKey::LoadBinary(stream);
}

void NiLinPosKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i)
        NiPosKey::SaveBinary(stream, &pkKeys[i * 4]);
}

void NiLinPosKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiPosKey::SaveBinary(stream, pkKey);
}
