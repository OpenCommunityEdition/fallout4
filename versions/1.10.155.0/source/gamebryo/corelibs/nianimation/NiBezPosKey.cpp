#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibezposkey.h"
#include "gamebryo/corelibs/nianimation/nibezposkey.local.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern int NiBezPosKeyautoloaderresult;
extern bool bRegistered;

NiBezPosKeyautoloader::NiBezPosKeyautoloader() {
    NiBezPosKeyautoloaderresult = NiBezPosKey::RegisterLoader();
}

int NiBezPosKey::RegisterLoader() {
    if (bRegistered)
        return 0;
    bRegistered = true;
    ms_keysizes[8] = 64;
    ms_loaders[8] = CreateFromStream;
    ms_saves[8] = SaveToStream;
    ms_copies[8] = Copy;
    ms_arrays[8] = CreateArray;
    ms_deletes[8] = DeleteArray;
    ms_curves[8] = ComputeMaxCurvature;
    ms_interps[8] = Interpolate;
    ms_interpd1s[8] = InterpolateD1;
    ms_interpd2s[8] = InterpolateD2;
    ms_equals[8] = Equal;
    ms_fillderived[8] = FillDerivedVals;
    ms_inserts[8] = Insert;
    return 1;
}

void NiBezPosKey::RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType) {
    NiAnimationKey::ms_curves[eType + eContent * 3 * 2] = ComputeMaxCurvature;
    NiAnimationKey::ms_interps[eType + eContent * 3 * 2] = Interpolate;
    NiAnimationKey::ms_interpd1s[eType + eContent * 3 * 2] = InterpolateD1;
    NiAnimationKey::ms_interpd2s[eType + eContent * 3 * 2] = InterpolateD2;
    NiAnimationKey::ms_equals[eType + eContent * 3 * 2] = Equal;
    NiAnimationKey::ms_fillderived[eType + eContent * 3 * 2] = FillDerivedVals;
    NiAnimationKey::ms_inserts[eType + eContent * 3 * 2] = Insert;
}

void NiBezPosKey::Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey) {
    *static_cast<NiBezPosKey *>(pkNewKey) = *static_cast<const NiBezPosKey *>(pkOrigKey);
}

void NiBezPosKey::DeleteArray(NiAnimationKey *pkKeyArray) {
    if (pkKeyArray) {
        NiAnimationKey *rbx = &pkKeyArray[-1];
        MemoryManager::Instance().Deallocate(rbx);
    }
}

void NiBezPosKey::FillDerivedVals(NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned char) {
    NiAnimationKey *pkBezKeys = pkKeys;
    for (unsigned int i = 0; i < uiNumKeys - 1; ++i) {
        NiBezPosKey *pkBez0 = &static_cast<NiBezPosKey *>(pkBezKeys)[i];
        NiBezPosKey *pkBez1 = &static_cast<NiBezPosKey *>(pkBezKeys)[i + 1];
        pkBez0->m_A = operator*(3.0f, pkBez1->m_Pos - pkBez0->m_Pos) - (operator*(2.0f, pkBez0->m_OutTan) + pkBez1->m_InTan);
        pkBez0->m_B = pkBez0->m_OutTan + pkBez1->m_InTan - operator*(2.0f, pkBez1->m_Pos - pkBez0->m_Pos);
    }
}

void NiBezPosKey::LoadBinary(NiStream &stream) {
    NiPosKey::LoadBinary(stream);
    m_InTan.LoadBinary(stream);
    m_OutTan.LoadBinary(stream);
}

void NiBezPosKey::SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys) {
    for (unsigned int i = 0; i < uiNumKeys; ++i) {
        NiPosKey::SaveBinary(stream, &static_cast<NiBezPosKey *>(pkKeys)[i]);
        static_cast<NiBezPosKey *>(pkKeys)[i].m_InTan.SaveBinary(stream);
        static_cast<NiBezPosKey *>(pkKeys)[i].m_OutTan.SaveBinary(stream);
    }
}

void NiBezPosKey::SaveBinary(NiStream &stream, NiAnimationKey *pkKey) {
    NiPosKey::SaveBinary(stream, pkKey);
    static_cast<NiBezPosKey *>(pkKey)->m_InTan.SaveBinary(stream);
    static_cast<NiBezPosKey *>(pkKey)->m_OutTan.SaveBinary(stream);
}
